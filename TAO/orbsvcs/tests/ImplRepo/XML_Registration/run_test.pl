eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
    & eval 'exec perl -S $0 $argv:q'
    if 0;

use strict;
use warnings;
use lib "$ENV{ACE_ROOT}/bin";
use PerlACE::TestTarget;

my $target = PerlACE::TestTarget::create_target (1) or die "Create target 1 failed";
my $ior = "locator.ior";
my $store = "registry.xml";
my $log = "registration.log";
my $service = "$ENV{TAO_ROOT}/orbsvcs/ImplRepo_Service";
my $locator = $target->CreateProcess ("$service/tao_imr_locator",
    "-x " . $target->LocalFile ($store) . " -o " . $target->LocalFile ($ior));
my $admin = $target->CreateProcess ("$service/tao_imr");
my $reference = "-ORBInitRef ImplRepoService=file://" . $target->LocalFile ($ior);
my $running = 0;

sub start_locator {
    $target->DeleteFile ($ior);
    $locator->Spawn () == 0 or die "ERROR: locator failed to start\n";
    $running = 1;
    $target->WaitForFileTimed ($ior, $target->ProcessStartWaitInterval ()) == 0
        or die "ERROR: locator IOR was not published\n";
}

sub stop_locator {
    my $status = $locator->TerminateWaitKill ($target->ProcessStopWaitInterval ());
    $running = 0;
    $status == 0 or die "ERROR: locator returned $status\n";
}

sub admin_command {
    my ($arguments) = @_;
    $admin->Arguments ("$reference $arguments");
    my $status = $admin->SpawnWaitKill ($target->ProcessStartWaitInterval ());
    $status == 0 or die "ERROR: tao_imr $arguments returned $status\n";
}

END {
    if ($running) {
        $locator->Kill ();
        $locator->TimedWait (1);
    }
    $target->DeleteFile ($_) for ($ior, $store, $log);
}

$target->DeleteFile ($store);
$target->DeleteFile ($log);
start_locator ();
my $command = "command-" . ("0123456789" x 500);
admin_command ('add "Research&Test" -a MANUAL -e "A&B=R&D=1" -e "EMPTY=" -c ' . $command);
stop_locator ();

start_locator ();
admin_command ('-ORBLogFile "' . $target->LocalFile ($log) . '" list "Research&Test"');
$target->GetFile ($log) == 0 or die "ERROR: cannot retrieve $log\n";
open my $fh, '<', $log or die "ERROR: cannot open $log: $!\n";
my @lines = <$fh>;
my $found = grep { /Environment Variable: A&B=R&D=1\s*$/ } @lines;
my $found_empty = grep { /Environment Variable: EMPTY=\s*$/ } @lines;
my $found_command = grep { /Command Line: \Q$command\E\s*$/ } @lines;
close $fh;
unlink $log;
$found_command == 1 or die "ERROR: saved command line was truncated or changed\n";
$found == 1 or die "ERROR: saved registration did not preserve A&B=R&D=1\n";
$found_empty == 1 or die "ERROR: saved registration did not preserve the empty value\n";
stop_locator ();
