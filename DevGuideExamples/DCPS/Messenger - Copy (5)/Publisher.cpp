#include "MessengerTypeSupportImpl.h"

#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/WaitSet.h>
#include <dds/DCPS/StaticIncludes.h>

#include <dds/DdsDcpsInfrastructureC.h>
#include <dds/DdsDcpsPublicationC.h>

#include <ace/Log_Msg.h>

int ACE_TMAIN(int argc, ACE_TCHAR* argv[]) {
  try {
    DDS::DomainParticipantFactory_var dpf = TheParticipantFactoryWithArgs(argc, argv);

    DDS::DomainParticipant_var participant = dpf->create_participant(
      42, PARTICIPANT_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    if (!participant) return 1;

    Messenger::MessageTypeSupport_var ts = new Messenger::MessageTypeSupportImpl;

    if (ts->register_type(participant, "") != DDS::RETCODE_OK) return 1;

    CORBA::String_var type_name = ts->get_type_name();

    DDS::Topic_var topic = participant->create_topic("Student Info", type_name,
      TOPIC_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    if (!topic) return 1;

    DDS::Publisher_var publisher = participant->create_publisher(
      PUBLISHER_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    DDS::DataWriter_var writer = publisher->create_datawriter(topic,
      DATAWRITER_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    Messenger::MessageDataWriter_var message_writer = Messenger::MessageDataWriter::_narrow(writer);

    DDS::StatusCondition_var condition = writer->get_statuscondition();
    condition->set_enabled_statuses(DDS::PUBLICATION_MATCHED_STATUS);
    DDS::WaitSet_var ws = new DDS::WaitSet;
    ws->attach_condition(condition);

    while (true) {
      DDS::PublicationMatchedStatus matches;
      if (writer->get_publication_matched_status(matches) != DDS::RETCODE_OK) return 1;
      if (matches.current_count >= 1) break;

      DDS::ConditionSeq conditions;
      DDS::Duration_t timeout = { 60, 0 };
      if (ws->wait(conditions, timeout) != DDS::RETCODE_OK) return 1;
    }

    ws->detach_condition(condition);

    // Sample student data
    const char* names[10] = {
      "Alice", "Bob", "Charlie", "Daisy", "Ethan",
      "Fiona", "George", "Hannah", "Ian", "Jenny"
    };

    for (int i = 0; i < 10; ++i) {
      Messenger::Message msg;
      msg.student_name = CORBA::string_dup(names[i]);
      msg.college_name = CORBA::string_dup("XYZ College");
      msg.course = CORBA::string_dup("Computer Science");
      msg.study_year = 1 + (i % 4);
      msg.reg_number = 1000 + i;

      DDS::ReturnCode_t error = message_writer->write(msg, DDS::HANDLE_NIL);
      if (error != DDS::RETCODE_OK) {
        ACE_ERROR((LM_ERROR, "Write failed: %d\n", error));
      }
    }

    DDS::Duration_t timeout = { 30, 0 };
    message_writer->wait_for_acknowledgments(timeout);

    participant->delete_contained_entities();
    dpf->delete_participant(participant);
    TheServiceParticipant->shutdown();

  }
  catch (const CORBA::Exception& e) {
    e._tao_print_exception("Exception caught in main():");
    return 1;
  }

  return 0;
}
