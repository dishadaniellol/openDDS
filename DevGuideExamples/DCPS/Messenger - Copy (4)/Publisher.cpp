#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/WaitSet.h>
#include <dds/DCPS/StaticIncludes.h>
#include "MessengerTypeSupportImpl.h"
#include <iostream>

int ACE_TMAIN(int, ACE_TCHAR* []) {
  try {
    DDS::DomainParticipantFactory_var dpf = TheParticipantFactoryWithArgs(__argc, __argv);
    DDS::DomainParticipant_var participant = dpf->create_participant(
      42, PARTICIPANT_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    Messenger::MessageTypeSupport_var ts = new Messenger::MessageTypeSupportImpl();
    ts->register_type(participant, "");

    CORBA::String_var type_name = ts->get_type_name();
    DDS::Topic_var topic = participant->create_topic(
      "StudentTopic", type_name, TOPIC_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    DDS::Publisher_var pub = participant->create_publisher(
      PUBLISHER_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    DDS::DataWriter_var dw = pub->create_datawriter(
      topic, DATAWRITER_QOS_DEFAULT, nullptr, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

    Messenger::MessageDataWriter_var mdw = Messenger::MessageDataWriter::_narrow(dw);

    Messenger::Message students[10] = {
      {101, "Alice", "MIT", "CS", "2nd Year"},
      {102, "Bob", "Stanford", "Electrical Engg", "3rd Year"},
      {103, "Charlie", "Harvard", "Mechanical Engg", "1st Year"},
      {104, "David", "IIT Delhi", "Civil Engg", "4th Year"},
      {105, "Eve", "Oxford", "Physics", "2nd Year"},
      {106, "Faythe", "Cambridge", "Mathematics", "3rd Year"},
      {107, "Grace", "ETH Zurich", "Data Science", "1st Year"},
      {108, "Heidi", "NUS", "Computer Engg", "4th Year"},
      {109, "Ivan", "UCLA", "Biotech", "2nd Year"},
      {110, "Judy", "TUM", "Robotics", "3rd Year"}
    };

    for (int i = 0; i < 10; ++i) {
      DDS::ReturnCode_t error = mdw->write(students[i], DDS::HANDLE_NIL);
      if (error != DDS::RETCODE_OK) {
        std::cerr << "ERROR: write returned " << error << std::endl;
      }
    }

    DDS::Duration_t delay = { 2, 0 };
    ACE_OS::sleep(delay);

    participant->delete_contained_entities();
    dpf->delete_participant(participant);
    TheServiceParticipant->shutdown();

  }
  catch (CORBA::Exception& e) {
    std::cerr << "Exception: " << e << std::endl;
    return 1;
  }

  return 0;
}
