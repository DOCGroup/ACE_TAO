eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
     & eval 'exec perl -S $0 $argv:q'
     if 0;

use lib "$ENV{ACE_ROOT}/bin";
use PerlACE::TestTarget;

$status = 0;
$debug_level = '0';

foreach $i (@ARGV) {
    if ($i eq '-debug') {
        $debug_level = '10';
    }
}

my $server = PerlACE::TestTarget::create_target (1) || die "Create target 1 failed\n";
my $client = PerlACE::TestTarget::create_target (2) || die "Create target 2 failed\n";

my $first = "first.ior";
my $second = "second.ior";
my $server_first = $server->LocalFile ($first);
my $server_second = $server->LocalFile ($second);
my $client_first = $client->LocalFile ($first);
my $client_second = $client->LocalFile ($second);
$server->DeleteFile ($first);
$server->DeleteFile ($second);
$client->DeleteFile ($first);
$client->DeleteFile ($second);

$SV = $server->CreateProcess ("server", "-ORBdebuglevel $debug_level -ORBVerboseLogging 1 -f $server_first -s $server_second");
my $conf_file = "exclusive$PerlACE::svcconf_ext";
my $client_conf = $client->LocalFile ($conf_file);

# First run with the default muxed transport and keep the server
# running, then with the exclusive transport mux strategy.
$CL = $client->CreateProcess ("client", "-ORBdebuglevel $debug_level -ORBVerboseLogging 1 -f file://$client_first -s file://$client_second -n");
$CLX = $client->CreateProcess ("client", "-ORBdebuglevel $debug_level -ORBVerboseLogging 1 -ORBSvcConf $client_conf -f file://$client_first -s file://$client_second");
$server_status = $SV->Spawn ();

if ($server_status != 0) {
    print STDERR "ERROR: server returned $server_status\n";
    exit 1;
}

# The server writes the second IOR last.
if ($server->WaitForFileTimed ($second,
                               $server->ProcessStartWaitInterval()) == -1) {
    print STDERR "ERROR: cannot find file <$server_second>\n";
    $SV->Kill (); $SV->TimedWait (1);
    exit 1;
}

foreach $ior ($first, $second) {
    if ($server->GetFile ($ior) == -1) {
        print STDERR "ERROR: cannot retrieve file <$ior>\n";
        $SV->Kill (); $SV->TimedWait (1);
        exit 1;
    }
    if ($client->PutFile ($ior) == -1) {
        print STDERR "ERROR: cannot set file <$ior>\n";
        $SV->Kill (); $SV->TimedWait (1);
        exit 1;
    }
}

$client_status = $CL->SpawnWaitKill ($client->ProcessStartWaitInterval());

if ($client_status != 0) {
    print STDERR "ERROR: client returned $client_status\n";
    $status = 1;
}

if ($client->PutFile ($conf_file) == -1) {
    print STDERR "ERROR: cannot set file <$client_conf>\n";
    $SV->Kill (); $SV->TimedWait (1);
    exit 1;
}

$client_status = $CLX->SpawnWaitKill ($client->ProcessStartWaitInterval());

if ($client_status != 0) {
    print STDERR "ERROR: exclusive client returned $client_status\n";
    $status = 1;
}

$server_status = $SV->WaitKill ($server->ProcessStopWaitInterval());

if ($server_status != 0) {
    print STDERR "ERROR: server returned $server_status\n";
    $status = 1;
}

$server->GetStderrLog();
$client->GetStderrLog();

$server->DeleteFile ($first);
$server->DeleteFile ($second);
$client->DeleteFile ($first);
$client->DeleteFile ($second);

exit $status;
