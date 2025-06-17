#include "MessengerTypeSupportImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/WaitSet.h>
#include <iostream>
#include <fstream>
#include <map>
#include <string>

struct ResourceMapping {
  int resource_id;
  std::string role_desc;
};

std::map<std::string, ResourceMapping> load_uuid_mappings() {
  std::map<std::string, ResourceMapping> mappings;
  std::ifstream file("uuid_mappings.txt");  // Changed to your filename

  std::cout << "Loading UUID mappings from: uuid_mappings.txt" << std::endl;

  if (!file.is_open()) {
    std::cerr << "ERROR: Could not open uuid_mappings.txt!" << std::endl;
    std::cerr << "Make sure the file exists in the current working directory." << std::endl;
    return mappings;
  }

  std::string line;
  int line_num = 0;
  while (std::getline(file, line)) {
    line_num++;
    size_t pos1 = line.find(',');
    size_t pos2 = line.find(',', pos1 + 1);
    if (pos1 != std::string::npos && pos2 != std::string::npos) {
      std::string uuid = line.substr(0, pos1);
      try {
        int resource_id = std::stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
        std::string role_desc = line.substr(pos2 + 1);
        mappings[uuid] = { resource_id, role_desc };

        std::cout << "Loaded mapping - Line " << line_num << ": "
          << "UUID=" << uuid << ", "
          << "ID=" << resource_id << ", "
          << "Role=" << role_desc << std::endl;
      }
      catch (...) {
        std::cerr << "ERROR: Invalid format in line " << line_num << std::endl;
      }
    }
    else {
      std::cerr << "ERROR: Invalid format in line " << line_num
        << " (expected UUID,ID,Role)" << std::endl;
    }
  }

  std::cout << "Total mappings loaded: " << mappings.size() << std::endl;
  return mappings;
}

int ACE_TMAIN(int argc, ACE_TCHAR* argv[]) {
  try {
    if (argc < 2) {
      std::cerr << "Usage: " << argv[0] << " <0=Registry|1=Engine>" << std::endl;
      return 1;
    }
    int mode = atoi(argv[1]);

    DDS::DomainParticipantFactory_var dpf =
      TheParticipantFactoryWithArgs(argc, argv);
    DDS::DomainParticipant_var participant =
      dpf->create_participant(42, PARTICIPANT_QOS_DEFAULT, 0, 0);

    if (mode == 1) { // Engine - Sends requests
      Messenger::ResourceRequestTypeSupport_var ts =
        new Messenger::ResourceRequestTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "ResourceRequestTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var writer =
        publisher->create_datawriter(topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceRequestDataWriter_var message_writer =
        Messenger::ResourceRequestDataWriter::_narrow(writer);

      Messenger::ResourceRequest request;
      request.uuid = "engine-8765-4321"; // Test different UUIDs here
      request.node_name = "EngineNode1";

      message_writer->write(request, DDS::HANDLE_NIL);
      std::cout << "Engine sent request:\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;
    }
    else { // Registry - Processes requests
      auto uuid_mappings = load_uuid_mappings();
      if (uuid_mappings.empty()) {
        std::cerr << "FATAL: No valid UUID mappings loaded. Exiting." << std::endl;
        return 1;
      }

      // Setup request subscriber
      Messenger::ResourceRequestTypeSupport_var ts_request =
        new Messenger::ResourceRequestTypeSupportImpl;
      ts_request->register_type(participant, "");
      DDS::Topic_var request_topic = participant->create_topic(
        "ResourceRequestTopic", ts_request->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      DDS::DataReader_var reader =
        subscriber->create_datareader(request_topic, DATAREADER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceRequestDataReader_var request_reader =
        Messenger::ResourceRequestDataReader::_narrow(reader);

      // Setup response publisher
      Messenger::ResourceResponseTypeSupport_var ts_response =
        new Messenger::ResourceResponseTypeSupportImpl;
      ts_response->register_type(participant, "");
      DDS::Topic_var response_topic = participant->create_topic(
        "ResourceResponseTopic", ts_response->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var writer =
        publisher->create_datawriter(response_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceResponseDataWriter_var response_writer =
        Messenger::ResourceResponseDataWriter::_narrow(writer);

      std::cout << "Registry ready. Waiting for requests..." << std::endl;

      // Main processing loop
      Messenger::ResourceRequest request;
      DDS::SampleInfo info;
      while (true) {
        if (request_reader->take_next_sample(request, info) == DDS::RETCODE_OK && info.valid_data) {
          std::cout << "\nReceived request for UUID: " << request.uuid.in() << std::endl;

          auto it = uuid_mappings.find(request.uuid.in());
          if (it != uuid_mappings.end()) {
            Messenger::ResourceResponse response;
            response.uuid = request.uuid;
            response.resource_id = it->second.resource_id;
            response.logical_role_desc = it->second.role_desc.c_str();

            response_writer->write(response, DDS::HANDLE_NIL);
            std::cout << "Sent response:\n"
              << "  UUID: " << response.uuid.in() << "\n"
              << "  Resource ID: " << response.resource_id << "\n"
              << "  Role: " << response.logical_role_desc.in() << "\n"
              << std::endl;
          }
          else {
            std::cerr << "ERROR: No mapping found for UUID: " << request.uuid.in() << std::endl;
            std::cout << "Known UUIDs:" << std::endl;
            for (const auto& pair : uuid_mappings) {
              std::cout << "  " << pair.first << std::endl;
            }
          }
        }
        ACE_OS::sleep(1);
      }
    }

    // Cleanup (Engine mode only)
    ACE_OS::sleep(3);
    participant->delete_contained_entities();
    dpf->delete_participant(participant);
    TheServiceParticipant->shutdown();
  }
  catch (const CORBA::Exception& e) {
    e._tao_print_exception("Exception caught:");
    return 1;
  }
  return 0;
}
