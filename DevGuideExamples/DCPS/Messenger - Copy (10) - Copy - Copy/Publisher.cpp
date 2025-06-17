#include "MessengerTypeSupportImpl.h"
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/WaitSet.h>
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

    if (mode == 1) { // GVA Resource
      // Publish requestResourceId (Resource -> Registry)
      Messenger::ResourceRequestTypeSupport_var request_ts =
        new Messenger::ResourceRequestTypeSupportImpl;
      request_ts->register_type(participant, "");
      DDS::Topic_var request_topic = participant->create_topic(
        "requestResourceId", request_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var request_writer =
        publisher->create_datawriter(request_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceRequestDataWriter_var request_message_writer =
        Messenger::ResourceRequestDataWriter::_narrow(request_writer);

      Messenger::ResourceRequest request;
      request.uuid = "resource-1234-5678";
      request.node_name = "EngineNode1";

      request_message_writer->write(request, DDS::HANDLE_NIL);
      std::cout << "GVA Resource publishing requestResourceId:\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;

      // Publish Registered_Resource (Resource -> Registry and other Resources)
      Messenger::RegisteredResourceTypeSupport_var registered_ts =
        new Messenger::RegisteredResourceTypeSupportImpl;
      registered_ts->register_type(participant, "");
      DDS::Topic_var registered_topic = participant->create_topic(
        "Registered_Resource", registered_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var registered_writer =
        publisher->create_datawriter(registered_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::RegisteredResourceDataWriter_var registered_message_writer =
        Messenger::RegisteredResourceDataWriter::_narrow(registered_writer);

      Messenger::RegisteredResource registered;
      registered.uuid = request.uuid;
      registered.resource_id = 0; // Will be updated after response
      registered.logical_role_desc = "Unassigned";

      registered_message_writer->write(registered, DDS::HANDLE_NIL);
      std::cout << "GVA Resource publishing Registered_Resource:\n"
        << "  UUID: " << registered.uuid.in() << "\n"
        << "  Resource ID: " << registered.resource_id << "\n"
        << "  Role: " << registered.logical_role_desc.in() << "\n"
        << std::endl;
    }
    else { // GVA Registry Service
      // Publish Resource_Registry (Registry -> Resources)
      Messenger::ResourceRegistryTypeSupport_var registry_ts =
        new Messenger::ResourceRegistryTypeSupportImpl;
      registry_ts->register_type(participant, "");
      DDS::Topic_var registry_topic = participant->create_topic(
        "Resource_Registry", registry_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);

      DDS::Publisher_var publisher =
        participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var registry_writer =
        publisher->create_datawriter(registry_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceRegistryDataWriter_var registry_message_writer =
        Messenger::ResourceRegistryDataWriter::_narrow(registry_writer);

      Messenger::ResourceRegistry registry;
      registry.request_topic = "requestResourceId";

      registry_message_writer->write(registry, DDS::HANDLE_NIL);
      std::cout << "GVA Registry publishing Resource_Registry:\n"
        << "  Request Topic: " << registry.request_topic.in() << "\n"
        << std::endl;

      // Publish supplyResourceId (Registry -> Resource)
      Messenger::ResourceResponseTypeSupport_var response_ts =
        new Messenger::ResourceResponseTypeSupportImpl;
      response_ts->register_type(participant, "");
      DDS::Topic_var response_topic = participant->create_topic(
        "supplyResourceId", response_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var response_writer =
        publisher->create_datawriter(response_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResourceResponseDataWriter_var response_message_writer =
        Messenger::ResourceResponseDataWriter::_narrow(response_writer);

      Messenger::ResourceResponse response;
      response.uuid = "resource-1234-5678";
      response.resource_id = 1001;
      response.logical_role_desc = "PrimaryEngine";

      response_message_writer->write(response, DDS::HANDLE_NIL);
      std::cout << "GVA Registry publishing supplyResourceId:\n"
        << "  UUID: " << response.uuid.in() << "\n"
        << "  Resource ID: " << response.resource_id << "\n"
        << "  Role: " << response.logical_role_desc.in() << "\n"
        << std::endl;

      // Publish unmapDescriptor (Registry -> Resource)
      Messenger::UnmapDescriptorTypeSupport_var unmap_ts =
        new Messenger::UnmapDescriptorTypeSupportImpl;
      unmap_ts->register_type(participant, "");
      DDS::Topic_var unmap_topic = participant->create_topic(
        "unmapDescriptor", unmap_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var unmap_writer =
        publisher->create_datawriter(unmap_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::UnmapDescriptorDataWriter_var unmap_message_writer =
        Messenger::UnmapDescriptorDataWriter::_narrow(unmap_writer);

      Messenger::UnmapDescriptor unmap;
      unmap.uuid = "resource-1234-5678";
      unmap.logical_role_desc = "PrimaryEngine";

      unmap_message_writer->write(unmap, DDS::HANDLE_NIL);
      std::cout << "GVA Registry publishing unmapDescriptor:\n"
        << "  UUID: " << unmap.uuid.in() << "\n"
        << "  Role: " << unmap.logical_role_desc.in() << "\n"
        << std::endl;

      // Publish resetResource (Registry -> Resource)
      Messenger::ResetResourceTypeSupport_var reset_ts =
        new Messenger::ResetResourceTypeSupportImpl;
      reset_ts->register_type(participant, "");
      DDS::Topic_var reset_topic = participant->create_topic(
        "resetResource", reset_ts->get_type_name(), TOPIC_QOS_DEFAULT, 0, 0);
      DDS::DataWriter_var reset_writer =
        publisher->create_datawriter(reset_topic, DATAWRITER_QOS_DEFAULT, 0, 0);
      Messenger::ResetResourceDataWriter_var reset_message_writer =
        Messenger::ResetResourceDataWriter::_narrow(reset_writer);

      Messenger::ResetResource reset;
      reset.uuid = "resource-1234-5678";

      reset_message_writer->write(reset, DDS::HANDLE_NIL);
      std::cout << "GVA Registry publishing resetResource:\n"
        << "  UUID: " << reset.uuid.in() << "\n"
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
