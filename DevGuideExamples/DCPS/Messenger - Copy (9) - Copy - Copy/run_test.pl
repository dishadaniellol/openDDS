eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
    & eval 'exec perl -S $0 $argv:q'
    if 0;

use Env (DDS_ROOT);
use lib "$DDS_ROOT/bin";
use Env (ACE_ROOT);
use lib "$ACE_ROOT/bin";
use PerlDDS::Run_Test;
use strict;

my $test = new PerlDDS::TestFramework();
$test->{dcps_debug_level} = 0;
$test->{dcps_transport_debug_level} = 0;

# Explicit InfoRepo startup
my $info_repo_pid = $test->setup_discovery(
    "-ORBListenEndpoints iiop://127.0.0.1:12345 " .
    "-o repo.ior -DCPSPendingTimeout 3"
);

# Launch components with proper delays
print "Launching Registry Subscriber (mode 0)...\n";
system("start cmd /k \"subscriber 0 & pause\"");
sleep(3);

print "Launching Engine Publisher (mode 1)...\n";
system("start cmd /k \"publisher 1 & pause\"");
sleep(3);

print "Launching Registry Publisher (mode 0)...\n";
system("start cmd /k \"publisher 0 & pause\"");
sleep(3);

print "Launching Engine Subscriber (mode 1)...\n";
system("start cmd /k \"subscriber 1 & pause\"");
sleep(3);

print "Launching Unmap Publisher (mode 2)...\n";
system("start cmd /k \"publisher 2 & pause\"");
sleep(3);

print "Launching Unmap Subscriber (mode 2)...\n";
system("start cmd /k \"subscriber 2 & pause\"");
sleep(3);

# Wait for completion
sleep(20);

# Improved InfoRepo shutdown
if ($info_repo_pid) {
    print "Shutting down DCPSInfoRepo (PID: $info_repo_pid)...\n";
    kill('TERM', $info_repo_pid);
    sleep(2);
    
    if (kill(0, $info_repo_pid)) {
        print "Force killing DCPSInfoRepo...\n";
        kill('KILL', $info_repo_pid);
    }
}

exit 0;
