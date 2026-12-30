eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
     & eval 'exec perl -S $0 $argv:q'
     if 0;

use strict;
use warnings;
use lib "$ENV{ACE_ROOT}/bin";
use PerlACE::TestTarget;

my $target = PerlACE::TestTarget::create_target (1) || die "Create target 1 failed\n";
my $test = $target->CreateProcess ("EventType_Test");
my $status = $test->SpawnWaitKill ($target->ProcessStartWaitInterval ());

if ($status != 0) {
    print STDERR "ERROR: EventType_Test returned $status\n";
    exit 1;
}

exit 0;
