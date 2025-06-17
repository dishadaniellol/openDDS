#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/StaticIncludes.h>

#include "MessengerTypeSupportImpl.h"

#include <dds/DCPS/PublisherImpl.h>
#include <dds/DCPS/DataWriterImpl.h>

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
    std::cerr << "Failed to register type" << std::endl;
    return 1;
  }

  CORBA::String_var type_name = ts->get_type_name();

  DDS::Topic_var topic =
    participant->create_topic("StudentTopic",
      type_name,
      TOPIC_QOS_DEFAULT,
      0,
      OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::Publisher_var pub = participant->create_publisher(PUBLISHER_QOS_DEFAULT, 0, OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  DDS::DataWriter_var writer = pub->create_datawriter(topic,
    DATAWRITER_QOS_DEFAULT,
    0,
    OpenDDS::DCPS::DEFAULT_STATUS_MASK);

  Messenger::StudentDataWriter_var student_writer = Messenger::StudentDataWriter::_narrow(writer);

  if (!student_writer) {
    std::cerr << "Failed to narrow writer" << std::endl;
    return 1;
  }

  Messenger::Student students[10] = {
      {1, "Alice", 3.8}, {2, "Bob", 3.5},     {3, "Charlie", 3.2},
      {4, "Diana", 3.9}, {5, "Ethan", 3.4},   {6, "Fiona", 3.7},
      {7, "George", 3.3}, {8, "Hannah", 3.6}, {9, "Ian", 3.1},
      {10, "Jane", 3.85} };

  for (int i = 0; i < 10; ++i) {
    DDS::ReturnCode_t error = student_writer->write(students[i], DDS::HANDLE_NIL);
    if (error != DDS::RETCODE_OK) {
      std::cerr << "Failed to write student " << i + 1 << std::endl;
    }
    else {
      std::cout << "Published student " << students[i].name << std::endl;
    }
  }

  DDS::Duration_t timeout = { 5, 0 };  // 5 seconds
  participant->delete_contained_entities();
  dpf->delete_participant(participant);
  TheServiceParticipant->shutdown();

  return 0;
}
