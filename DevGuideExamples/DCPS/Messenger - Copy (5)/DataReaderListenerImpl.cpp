#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportImpl.h"

#include <iostream>
#include <ace/Log_Msg.h>
#include <ace/OS_NS_stdlib.h>

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  Messenger::MessageDataReader_var reader_i = Messenger::MessageDataReader::_narrow(reader);
  if (!reader_i) return;

  Messenger::Message message;
  DDS::SampleInfo info;

  while (reader_i->take_next_sample(message, info) == DDS::RETCODE_OK) {
    if (info.valid_data) {
      std::cout << "Student Info:\n"
        << "  Name:        " << message.student_name.in() << "\n"
        << "  College:     " << message.college_name.in() << "\n"
        << "  Course:      " << message.course.in() << "\n"
        << "  Year:        " << message.study_year << "\n"
        << "  Reg Number:  " << message.reg_number << "\n"
        << "-----------------------------------\n";
    }
  }
}

void DataReaderListenerImpl::on_requested_deadline_missed(DDS::DataReader_ptr, const DDS::RequestedDeadlineMissedStatus&) {}
void DataReaderListenerImpl::on_requested_incompatible_qos(DDS::DataReader_ptr, const DDS::RequestedIncompatibleQosStatus&) {}
void DataReaderListenerImpl::on_sample_rejected(DDS::DataReader_ptr, const DDS::SampleRejectedStatus&) {}
void DataReaderListenerImpl::on_liveliness_changed(DDS::DataReader_ptr, const DDS::LivelinessChangedStatus&) {}
void DataReaderListenerImpl::on_subscription_matched(DDS::DataReader_ptr, const DDS::SubscriptionMatchedStatus&) {}
void DataReaderListenerImpl::on_sample_lost(DDS::DataReader_ptr, const DDS::SampleLostStatus&) {}
