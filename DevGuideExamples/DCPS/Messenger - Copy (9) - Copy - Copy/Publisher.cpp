#include "MessengerTypeSupportImpl.h"
#include "DataReaderListenerImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/WaitSet.h>
#include <iostream>

int ACE_TMAIN(int argc, ACE_TCHAR* argv[]) {
  try {
    if (argc < 2) {
      std::cerr << "Usage: " << argv[0] << " <0=Registry|1=Engine|2=Unmap>" << std::endl;
      return 1;
    }
    int mode = atoi(argv[1]);

    DDS::DomainParticipantFactory_var dpf =
      TheParticipantFactoryWithArgs(argc, argv);
    DDS::DomainParticipant_var participant =
      dpf->create_participant(42, PARTICIPANT_QOS_DEFAULT, 0, 0);

    if (mode == DataReaderListenerImpl::ENGINE) {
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
      request.uuid = "engine-1234-5678";
      request.node_name = "EngineNode1";

      message_writer->write(request, DDS::HANDLE_NIL);
      std::cout << "Engine published resource request:\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;
    }
    else if (mode == DataReaderListenerImpl::REGISTRY) {
      Messenger::ResourceResponseTypeSupport_var ts =
        new Messenger::ResourceResponseTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "ResourceResponseTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var writer =
        publisher->create_datawriter(topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceResponseDataWriter_var message_writer =
        Messenger::ResourceResponseDataWriter::_narrow(writer);

      Messenger::ResourceResponse response;
      response.uuid = "engine-1234-5678";
      response.resource_id = 1001;
      response.logical_role_desc = "PrimaryEngine";

      message_writer->write(response, DDS::HANDLE_NIL);
      std::cout << "Registry published resource response:\n"
        << "  UUID: " << response.uuid.in() << "\n"
        << "  Resource ID: " << response.resource_id << "\n"
        << "  Role: " << response.logical_role_desc.in() << "\n"
        << std::endl;
    }
    else if (mode == DataReaderListenerImpl::UNMAP_HANDLER) {
      Messenger::UnmapDescriptorTypeSupport_var ts =
        new Messenger::UnmapDescriptorTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "UnmapDescriptorTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var writer =
        publisher->create_datawriter(topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::UnmapDescriptorDataWriter_var message_writer =
        Messenger::UnmapDescriptorDataWriter::_narrow(writer);

      Messenger::UnmapDescriptor unmap;
      unmap.uuid = "engine-1234-5678";
      unmap.logical_role_desc = "PrimaryEngine";

      message_writer->write(unmap, DDS::HANDLE_NIL);
      std::cout << "Maintainer published unmap request:\n"
        << "  UUID: " << unmap.uuid.in() << "\n"
        << "  Role: " << unmap.logical_role_desc.in() << "\n"
        << std::endl;
    }

    ACE_OS::sleep(3);
    participant->delete_contained_entities();
    dpf->delete_participant(participant);
    TheServiceParticipant->shutdown();
    ACE_OS::sleep(1);
  }
  catch (const CORBA::Exception& e) {
    e._tao_print_exception("Exception caught:");
    return 1;
  }
  return 0;
}
