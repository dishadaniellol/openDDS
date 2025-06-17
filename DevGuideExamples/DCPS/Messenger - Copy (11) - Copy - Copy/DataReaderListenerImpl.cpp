#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportC.h"
#include "MessengerTypeSupportImpl.h"
#include <iostream>
#include <fstream>
#include <map>
#include <string>

struct ResourceMapping {
  int resource_id;
  std::string role_desc;
};

std::map<std::string, ResourceMapping> load_resource_mappings() {
  std::map<std::string, ResourceMapping> mappings;
  std::ifstream file("resource_mapping.txt");
  std::string line;

  while (std::getline(file, line)) {
    size_t pos1 = line.find(',');
    size_t pos2 = line.find(',', pos1 + 1);
    if (pos1 != std::string::npos && pos2 != std::string::npos) {
      std::string uuid = line.substr(0, pos1);
      int resource_id = std::stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
      std::string role_desc = line.substr(pos2 + 1);
      mappings[uuid] = { resource_id, role_desc };
    }
  }
  return mappings;
}

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  static const auto resource_mappings = load_resource_mappings();

  if (mode == 0) { // Registry
    Messenger::ResourceRequestDataReader_var reader_i =
      Messenger::ResourceRequestDataReader::_narrow(reader);
    Messenger::ResourceRequest request;
    DDS::SampleInfo info;

    if (reader_i->take_next_sample(request, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "Registry received request:\n"
        << "  UUID: " << request.uuid.in() << "\n"
        << "  Node: " << request.node_name.in() << "\n"
        << std::endl;

      // Look up the UUID in our mappings
      auto it = resource_mappings.find(request.uuid.in());
      if (it != resource_mappings.end()) {
        Messenger::ResourceResponse response;
        response.uuid = request.uuid;
        response.resource_id = it->second.resource_id;
        response.logical_role_desc = it->second.role_desc.c_str();

        if (response_writer) {
          response_writer->write(response, DDS::HANDLE_NIL);
          std::cout << "Sent response:\n"
            << "  UUID: " << response.uuid.in() << "\n"
            << "  Resource ID: " << response.resource_id << "\n"
            << "  Role: " << response.logical_role_desc.in() << "\n"
            << std::endl;
        }
      }
      else {
        std::cerr << "Error: Unknown UUID: " << request.uuid.in() << std::endl;
      }
    }
  }
  else { // Engine
    Messenger::ResourceResponseDataReader_var reader_i =
      Messenger::ResourceResponseDataReader::_narrow(reader);
    Messenger::ResourceResponse response;
    DDS::SampleInfo info;

    if (reader_i->take_next_sample(response, info) == DDS::RETCODE_OK && info.valid_data) {
      std::cout << "Engine received response:\n"
        << "  UUID: " << response.uuid.in() << "\n"
        << "  Resource ID: " << response.resource_id << "\n"
        << "  Role: " << response.logical_role_desc.in() << "\n"
        << std::endl;
    }
  }
}
