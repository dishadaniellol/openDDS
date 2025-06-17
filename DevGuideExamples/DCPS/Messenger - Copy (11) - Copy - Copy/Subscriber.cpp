#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <iostream>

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

    DataReaderListenerImpl* listener_impl = new DataReaderListenerImpl;
    listener_impl->mode = mode;
    DDS::DataReaderListener_var listener(listener_impl);

    if (mode == 0) { // Registry
      // Setup request topic (for receiving requests)
      Messenger::ResourceRequestTypeSupport_var ts_request =
        new Messenger::ResourceRequestTypeSupportImpl;
      ts_request->register_type(participant, "");
      DDS::Topic_var request_topic = participant->create_topic(
        "ResourceRequestTopic", ts_request->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      // Setup response topic (for sending responses)
      Messenger::ResourceResponseTypeSupport_var ts_response =
        new Messenger::ResourceResponseTypeSupportImpl;
      ts_response->register_type(participant, "");
      DDS::Topic_var response_topic = participant->create_topic(
        "ResourceResponseTopic", ts_response->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);

      // Create data reader for requests
      subscriber->create_datareader(request_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      // Create data writer for responses and store it in the listener
      DDS::DataWriter_var writer =
        publisher->create_datawriter(response_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      listener_impl->response_writer =
        Messenger::ResourceResponseDataWriter::_narrow(writer);

      std::cout << "Registry waiting for requests..." << std::endl;
    }
    else { // Engine
      Messenger::ResourceResponseTypeSupport_var ts =
        new Messenger::ResourceResponseTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "ResourceResponseTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "Engine waiting for responses..." << std::endl;
    }

    ACE_OS::sleep(30);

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
