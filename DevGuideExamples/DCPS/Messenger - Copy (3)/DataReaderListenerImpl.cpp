#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportC.h"

#include <iostream>

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  Messenger::StudentDataReader_var reader_i = Messenger::StudentDataReader::_narrow(reader);

  if (!reader_i) {
    std::cerr << "DataReaderListenerImpl::on_data_available: _narrow failed." << std::endl;
    return;
  }

  Messenger::Student student;
  DDS::SampleInfo info;

  while (DDS::RETCODE_OK == reader_i->take_next_sample(student, info)) {
    if (info.valid_data) {
      std::cout << "Received student data:" << std::endl;
      std::cout << "  ID:   " << student.id << std::endl;
      std::cout << "  Name: " << student.name << std::endl;
      std::cout << "  GPA:  " << student.gpa << std::endl << std::endl;
    }
  }
}
