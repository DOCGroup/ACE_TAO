eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
     & eval 'exec perl -S $0 $argv:q'
     if 0;

use strict;
use warnings;
use lib "$ENV{ACE_ROOT}/bin";
use PerlACE::TestTarget;

my $debug_level = 0;
foreach my $arg (@ARGV) {
    $debug_level = 10 if $arg eq '-debug';
}

my $primary = PerlACE::TestTarget::create_target (1) || die "Create target 1 failed\n";
my $secondary = PerlACE::TestTarget::create_target (2) || die "Create target 2 failed\n";
my $client = PerlACE::TestTarget::create_target (3) || die "Create target 3 failed\n";

my $primary_ior = "primary.ior";
my $secondary_ior = "secondary.ior";
my $ready_file = "ready";

my $SV1 = $primary->CreateProcess ("server", "-ORBdebuglevel $debug_level -o " . $primary->LocalFile ($primary_ior));
my $SV2 = $secondary->CreateProcess ("server",
    "-ORBdebuglevel $debug_level -o " . $secondary->LocalFile ($secondary_ior));
my $CL = $client->CreateProcess ("client", "-ORBdebuglevel $debug_level "
    . "-k file://" . $client->LocalFile ($primary_ior) . " "
    . "-m file://" . $client->LocalFile ($secondary_ior) . " "
    . "-r " . $client->LocalFile ($ready_file) . " -x");

sub remove_files {
    $primary->DeleteFile ($primary_ior);
    $secondary->DeleteFile ($secondary_ior);
    $client->DeleteFile ($primary_ior);
    $client->DeleteFile ($secondary_ior);
    $client->DeleteFile ($ready_file);
}

sub fail {
    my ($message) = @_;
    print STDERR "ERROR: $message\n";
    $CL->Kill (1);
    $SV1->Kill (1);
    $SV2->Kill (1);
    remove_files ();
    exit 1;
}

remove_files ();

if ($SV1->Spawn () != 0 || $SV2->Spawn () != 0) {
    fail ("Cannot start servers");
}

if ($primary->WaitForFileTimed ($primary_ior, $primary->ProcessStartWaitInterval ()) == -1
    || $secondary->WaitForFileTimed ($secondary_ior, $secondary->ProcessStartWaitInterval ()) == -1) {
    fail ("Cannot find server IOR files");
}

if ($primary->GetFile ($primary_ior) == -1 || $client->PutFile ($primary_ior) == -1
    || $secondary->GetFile ($secondary_ior) == -1 || $client->PutFile ($secondary_ior) == -1) {
    fail ("Cannot transfer server IOR files");
}

if ($CL->Spawn () != 0) {
    fail ("Cannot start client");
}

if ($client->WaitForFileTimed ($ready_file, $client->ProcessStartWaitInterval ()) == -1) {
    fail ("Client did not establish the primary connection");
}

# Simulate the original manual test's abrupt loss of the primary server.
$SV1->Kill (1);
$client->DeleteFile ($ready_file);

my $client_status = $CL->WaitKill ($client->ProcessStopWaitInterval ());
if ($client_status != 0) {
    fail ("Client returned $client_status");
}

my $server_status = $SV2->WaitKill ($secondary->ProcessStopWaitInterval ());
if ($server_status != 0) {
    fail ("Secondary server returned $server_status");
}

remove_files ();
exit 0;
