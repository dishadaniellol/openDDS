#include "DataReaderListenerImpl.h"
#include "StudentTypeSupportC.h"
#include <ace/Log_Msg.h>
#include <iostream>

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  StudentSystem::StudentDataReader_var reader_i = StudentSystem::StudentDataReader::_narrow(reader);
  if (!reader_i) {
    ACE_ERROR((LM_ERROR, ACE_TEXT("ERROR: _narrow failed!\n")));
    return;
  }

  StudentSystem::Student student;
  DDS::SampleInfo info;

  while (reader_i->take_next_sample(student, info) == DDS::RETCODE_OK) {
    if (info.valid_data) {
      std::cout << "Received Student Info:" << std::endl;
      std::cout << "Name: " << student.name << std::endl;
      std::cout << "Roll Number: " << student.roll_number << std::endl;
      std::cout << "Department: " << student.department << std::endl;
      std::cout << "GPA: " << student.gpa << std::endl;
    }
  }
}
