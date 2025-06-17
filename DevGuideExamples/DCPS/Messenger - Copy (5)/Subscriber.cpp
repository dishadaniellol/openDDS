#include "DataReaderListenerImpl.h"
#include "MessengerTypeSupportImpl.h"

#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/StaticIncludes.h>

#include <dds/DdsDcpsSubscriptionC.h>
#include <dds/DdsDcpsInfrastructureC.h>  // ✅ Required for WaitSet
#include <dds/DdsDcpsDomainC.h>
#include <dds/DdsDcpsTopicC.h>

#include <ace/Log_Msg.h>

int ACE_TMAIN(int argc, ACE_TCHAR* argv[]) {
  try {
    DDS::DomainParticipantFactory_var dpf = TheParticipantFactoryWithArgs(argc, argv);
    DDS::DomainParticipant_var participant = dpf->create_participant(
      42, PARTICIPANT_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    Messenger::MessageTypeSupport_var ts = new Messenger::MessageTypeSupportImpl;
    ts->register_type(participant, "");

    CORBA::String_var type_name = ts->get_type_name();

    DDS::Topic_var topic = participant->create_topic("Student Info", type_name,
      TOPIC_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    DDS::Subscriber_var subscriber = participant->create_subscriber(
      SUBSCRIBER_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    DDS::DataReaderListener_var listener(new DataReaderListenerImpl);

    DDS::DataReaderQos reader_qos;
    subscriber->get_default_datareader_qos(reader_qos);
    reader_qos.reliability.kind = DDS::RELIABLE_RELIABILITY_QOS;

    DDS::DataReader_var reader = subscriber->create_datareader(topic, reader_qos,
      listener, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    // Wait until publisher connects
    DDS::StatusCondition_var condition = reader->get_statuscondition();
    condition->set_enabled_statuses(DDS::SUBSCRIPTION_MATCHED_STATUS);
    DDS::WaitSet_var ws = new DDS::WaitSet;
    ws->attach_condition(condition);

    while (true) {
      DDS::SubscriptionMatchedStatus matches;
      if (reader->get_subscription_matched_status(matches) != DDS::RETCODE_OK) break;
      if (matches.current_count == 0 && matches.total_count > 0) break;

      DDS::ConditionSeq conditions;
      DDS::Duration_t timeout = { 60, 0 };
      ws->wait(conditions, timeout);
    }

    ws->detach_condition(condition);
    participant->delete_contained_entities();
    dpf->delete_participant(participant);
    TheServiceParticipant->shutdown();

  }
  catch (const CORBA::Exception& e) {
    e._tao_print_exception("Exception caught in Subscriber:");
    return 1;
  }

  return 0;
}
