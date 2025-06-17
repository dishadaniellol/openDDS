#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportC.h"
#include "MessengerTypeSupportImpl.h"
#include <iostream>

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  if (mode == 0) { // Registry
    Messenger::ResourceRequestDataReader_var reader_i =
      Messenger::ResourceRequestDataReader::_narrow(reader);
    Messenger::ResourceRequest request;
    DDS::SampleInfo info;

    if (reader_i->take_next_sample(request, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "1st Subscribe (Registry received request):\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;
    }
  }
  else { // Engine
    Messenger::ResourceResponseDataReader_var reader_i =
      Messenger::ResourceResponseDataReader::_narrow(reader);
    Messenger::ResourceResponse response;
    DDS::SampleInfo info;

    if (reader_i->take_next_sample(response, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "2nd Subscribe (Engine received response):\n"
        << "  UUID: " << response.uuid.in() << "\n"
        << "  Resource ID: " << response.resource_id << "\n"
        << "  Role: " << response.logical_role_desc.in() << "\n"
        << std::endl;
    }
  }
}
