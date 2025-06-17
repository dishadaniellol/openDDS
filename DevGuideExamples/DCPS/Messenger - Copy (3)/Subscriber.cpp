#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/StaticIncludes.h>

#include "MessengerTypeSupportImpl.h"
#include "DataReaderListenerImpl.h"

#include <iostream>

int main(int argc, char* argv[]) {
  DDS::DomainParticipantFactory_var dpf = TheParticipantFactoryWithArgs(argc, argv);

  DDS::DomainParticipant_var participant =
    dpf->create_participant(42,
      PARTICIPANT_QOS_DEFAULT,
      0,
      OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  Messenger::StudentTypeSupport_var ts = new Messenger::StudentTypeSupportImpl();

  if (ts->register_type(participant, "") != DDS::RETCODE_OK) {
    std::cerr << "Failed to register type." << std::endl;
    return 1;
  }

  CORBA::String_var type_name = ts->get_type_name();

  DDS::Topic_var topic =
    participant->create_topic("StudentTopic",
      type_name,
      TOPIC_QOS_DEFAULT,
      0,
      OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::Subscriber_var sub = participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::DataReaderListener_var listener(new DataReaderListenerImpl);

  DDS::DataReader_var reader = sub->create_datareader(topic,
    DATAREADER_QOS_DEFAULT,
    listener,
    OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  std::cout << "Subscriber is running. Waiting for data..." << std::endl;

  while (true) {
    ACE_OS::sleep(1);
  }

  return 0;
}
