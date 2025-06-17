#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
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

    DataReaderListenerImpl* listener_impl = new DataReaderListenerImpl;
    listener_impl->mode = mode;
    DDS::DataReaderListener_var listener(listener_impl);

    if (mode == DataReaderListenerImpl::REGISTRY) {
      Messenger::ResourceRequestTypeSupport_var ts =
        new Messenger::ResourceRequestTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "ResourceRequestTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "Registry waiting for resource requests..." << std::endl;
    }
    else if (mode == DataReaderListenerImpl::ENGINE) {
      Messenger::ResourceResponseTypeSupport_var ts =
        new Messenger::ResourceResponseTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "ResourceResponseTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "Engine waiting for registration responses..." << std::endl;
    }
    else if (mode == DataReaderListenerImpl::UNMAP_HANDLER) {
      Messenger::UnmapDescriptorTypeSupport_var ts =
        new Messenger::UnmapDescriptorTypeSupportImpl;
      ts->register_type(participant, "");
      DDS::Topic_var topic = participant->create_topic(
        "UnmapDescriptorTopic", ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Subscriber_var subscriber =
        participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "Registry waiting for unmap requests..." << std::endl;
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
