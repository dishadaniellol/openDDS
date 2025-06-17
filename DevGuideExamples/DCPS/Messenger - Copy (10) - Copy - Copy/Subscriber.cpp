#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <iostream>

int ACE_TMAIN(int argc, ACE_TCHAR* argv[]) {
  try {
    if (argc < 2) {
      std::cerr << "Usage: " << argv[0] << " <0=Registry|1=Resource>" << std::endl;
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

    DDS::Subscriber_var subscriber =
      participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, 0);

    if (mode == 0) { // GVA Registry Service
      // Subscribe to requestResourceId (from Resources)
      Messenger::ResourceRequestTypeSupport_var request_ts =
        new Messenger::ResourceRequestTypeSupportImpl;
      request_ts->register_type(participant, "");
      DDS::Topic_var request_topic = participant->create_topic(
        "requestResourceId", request_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(request_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      // Subscribe to Registered_Resource (from Resources)
      Messenger::RegisteredResourceTypeSupport_var registered_ts =
        new Messenger::RegisteredResourceTypeSupportImpl;
      registered_ts->register_type(participant, "");
      DDS::Topic_var registered_topic = participant->create_topic(
        "Registered_Resource", registered_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(registered_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "GVA Registry Service subscribed to:\n"
        << "- requestResourceId\n"
        << "- Registered_Resource\n"
        << "Waiting for messages..." << std::endl;
    }
    else { // GVA Resource
      // Subscribe to Resource_Registry (from Registry)
      Messenger::ResourceRegistryTypeSupport_var registry_ts =
        new Messenger::ResourceRegistryTypeSupportImpl;
      registry_ts->register_type(participant, "");
      DDS::Topic_var registry_topic = participant->create_topic(
        "Resource_Registry", registry_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(registry_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      // Subscribe to supplyResourceId (from Registry)
      Messenger::ResourceResponseTypeSupport_var response_ts =
        new Messenger::ResourceResponseTypeSupportImpl;
      response_ts->register_type(participant, "");
      DDS::Topic_var response_topic = participant->create_topic(
        "supplyResourceId", response_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(response_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      // Subscribe to unmapDescriptor (from Registry)
      Messenger::UnmapDescriptorTypeSupport_var unmap_ts =
        new Messenger::UnmapDescriptorTypeSupportImpl;
      unmap_ts->register_type(participant, "");
      DDS::Topic_var unmap_topic = participant->create_topic(
        "unmapDescriptor", unmap_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(unmap_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      // Subscribe to resetResource (from Registry)
      Messenger::ResetResourceTypeSupport_var reset_ts =
        new Messenger::ResetResourceTypeSupportImpl;
      reset_ts->register_type(participant, "");
      DDS::Topic_var reset_topic = participant->create_topic(
        "resetResource", reset_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      subscriber->create_datareader(reset_topic, DATAREADER_QOS_DEFAULT,
        listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

      std::cout << "GVA Resource subscribed to:\n"
        << "- Resource_Registry\n"
        << "- supplyResourceId\n"
        << "- unmapDescriptor\n"
        << "- resetResource\n"
        << "Waiting for messages..." << std::endl;
    }

    // Keep running for 30 seconds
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
