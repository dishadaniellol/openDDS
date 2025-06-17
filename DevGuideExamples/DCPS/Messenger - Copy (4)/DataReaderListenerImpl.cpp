#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportC.h"
#include <dds/DCPS/Service_Participant.h>
#include <iostream>

DataReaderListenerImpl::DataReaderListenerImpl() {}

DataReaderListenerImpl::~DataReaderListenerImpl() {}

void DataReaderListenerImpl::on_data_available(DDS::DataReader_ptr reader) {
  Messenger::MessageDataReader_var reader_i = Messenger::MessageDataReader::_narrow(reader);
  if (!reader_i) {
    std::cerr << "ERROR: _narrow failed." << std::endl;
    return;
  }

  Messenger::Message message;
  DDS::SampleInfo info;

  while (reader_i->take_next_sample(message, info) == DDS::RETCODE_OK) {
    if (info.valid_data) {
      ++received_count_;
      std::cout << "Received Student:" << std::endl;
      std::cout << "  Registration Number : " << message.reg_no << std::endl;
      std::cout << "  Name                : " << message.name.in() << std::endl;
      std::cout << "  College             : " << message.college.in() << std::endl;
      std::cout << "  Course              : " << message.course.in() << std::endl;
      std::cout << "  Year                : " << message.year.in() << std::endl;
      std::cout << "-------------------------------" << std::endl;
      if (received_count_ >= 10) {
        std::cout << "All 10 student records received. Exiting..." << std::endl;
        exit(0);
      }
    }
  }
}

void DataReaderListenerImpl::on_requested_deadline_missed(DDS::DataReader_ptr, const DDS::RequestedDeadlineMissedStatus&) {}
void DataReaderListenerImpl::on_requested_incompatible_qos(DDS::DataReader_ptr, const DDS::RequestedIncompatibleQosStatus&) {}
void DataReaderListenerImpl::on_sample_rejected(DDS::DataReader_ptr, const DDS::SampleRejectedStatus&) {}
void DataReaderListenerImpl::on_liveliness_changed(DDS::DataReader_ptr, const DDS::LivelinessChangedStatus&) {}
void DataReaderListenerImpl::on_subscription_matched(DDS::DataReader_ptr, const DDS::SubscriptionMatchedStatus&) {}
void DataReaderListenerImpl::on_sample_lost(DDS::DataReader_ptr, const DDS::SampleLostStatus&) {}
