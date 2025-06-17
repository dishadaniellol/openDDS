#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportC.h"
#include "MessengerTypeSupportImpl.h"
#include <iostream>

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  // Try to narrow to each possible type
  Messenger::ResourceRegistryDataReader_var registry_reader =
    Messenger::ResourceRegistryDataReader::_narrow(reader);
  if (registry_reader) {
    Messenger::ResourceRegistry registry;
    DDS::SampleInfo info;
    if (registry_reader->take_next_sample(registry, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Resource received Resource_Registry:\n"
        << "  Request Topic: " << registry.request_topic.in() << "\n"
        << std::endl;
    }
    return;
  }

  Messenger::ResourceRequestDataReader_var request_reader =
    Messenger::ResourceRequestDataReader::_narrow(reader);
  if (request_reader) {
    Messenger::ResourceRequest request;
    DDS::SampleInfo info;
    if (request_reader->take_next_sample(request, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Registry received requestResourceId:\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;
    }
    return;
  }

  Messenger::ResourceResponseDataReader_var response_reader =
    Messenger::ResourceResponseDataReader::_narrow(reader);
  if (response_reader) {
    Messenger::ResourceResponse response;
    DDS::SampleInfo info;
    if (response_reader->take_next_sample(response, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Resource received supplyResourceId:\n"
        << "  UUID: " << response.uuid.in() << "\n"
        << "  Resource ID: " << response.resource_id << "\n"
        << "  Role: " << response.logical_role_desc.in() << "\n"
        << std::endl;
    }
    return;
  }

  Messenger::UnmapDescriptorDataReader_var unmap_reader =
    Messenger::UnmapDescriptorDataReader::_narrow(reader);
  if (unmap_reader) {
    Messenger::UnmapDescriptor unmap;
    DDS::SampleInfo info;
    if (unmap_reader->take_next_sample(unmap, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Resource received unmapDescriptor:\n"
        << "  UUID: " << unmap.uuid.in() << "\n"
        << "  Role: " << unmap.logical_role_desc.in() << "\n"
        << std::endl;
      // Here you would implement the actual unmap logic
    }
    return;
  }

  Messenger::RegisteredResourceDataReader_var registered_reader =
    Messenger::RegisteredResourceDataReader::_narrow(reader);
  if (registered_reader) {
    Messenger::RegisteredResource registered;
    DDS::SampleInfo info;
    if (registered_reader->take_next_sample(registered, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Registry received Registered_Resource:\n"
        << "  UUID: " << registered.uuid.in() << "\n"
        << "  Resource ID: " << registered.resource_id << "\n"
        << "  Role: " << registered.logical_role_desc.in() << "\n"
        << std::endl;
    }
    return;
  }

  Messenger::ResetResourceDataReader_var reset_reader =
    Messenger::ResetResourceDataReader::_narrow(reader);
  if (reset_reader) {
    Messenger::ResetResource reset;
    DDS::SampleInfo info;
    if (reset_reader->take_next_sample(reset, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "GVA Resource received resetResource:\n"
        << "  UUID: " << reset.uuid.in() << "\n"
        << std::endl;
      // Here you would implement the actual reset logic
    }
    return;
  }

  std::cerr << "Error: Received unknown message type" << std::endl;
}
