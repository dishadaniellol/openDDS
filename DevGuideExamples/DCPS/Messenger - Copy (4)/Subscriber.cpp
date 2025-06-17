#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/StaticIncludes.h>
#include "MessengerTypeSupportImpl.h"
#include "DataReaderListenerImpl.h"

int ACE_TMAIN(int, ACE_TCHAR* []) {
  DDS::DomainParticipantFactory_var dpf = TheParticipantFactoryWithArgs(__argc, __argv);
  DDS::DomainParticipant_var participant = dpf->create_participant(
    42, PARTICIPANT_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  Messenger::MessageTypeSupport_var ts = new Messenger::MessageTypeSupportImpl();
  ts->register_type(participant, "");

  CORBA::String_var type_name = ts->get_type_name();
  DDS::Topic_var topic = participant->create_topic(
    "StudentTopic", type_name, TOPIC_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::Subscriber_var sub = participant->create_subscriber(
    SUBSCRIBER_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::DataReaderListener_var listener(new DataReaderListenerImpl);

  DDS::DataReader_var dr = sub->create_datareader(
    topic, DATAREADER_QOS_DEFAULT, listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  while (true) {
    ACE_OS::sleep(1);
  }

  return 0;
}
