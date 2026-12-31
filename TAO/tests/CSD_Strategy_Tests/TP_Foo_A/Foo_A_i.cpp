#include "Foo_A_i.h"
#include "AppShutdown.h"
#include "Foo_A_ClientEngine.h"
#include <algorithm>


Foo_A_i::Foo_A_i()
{
  for (unsigned i = 0; i < 5; i++)
    {
      this->op_count_[i] = 0;
    }
}

void
Foo_A_i::op1()
{
  this->op_count_[0] ++;
}

void
Foo_A_i::op2(CORBA::Long value)
{
  this->in_values_[1].push_back (value);
  this->op_count_[1] ++;
}

CORBA::Long
Foo_A_i::op3(CORBA::Long value)
{
  this->in_values_[2].push_back (value);
  this->op_count_[2] ++;
  return value;
}

void
Foo_A_i::op4(CORBA::Long value)
{
  this->in_values_[3].push_back (value);
  ++this->op_count_[3];
  this->report_completed_clients ();
}

void
Foo_A_i::op5()
{
  this->op_count_[4] ++;
  throw FooException();
}

void
Foo_A_i::done()
{
  ++this->clients_done_;
  this->report_completed_clients ();
}

void
Foo_A_i::report_completed_clients ()
{
  // CSD serializes this servant, but done() can overtake queued oneways.
  // Report only clients for which the expected oneways have also completed.
  unsigned const ready_clients =
    (std::min) (this->clients_done_, this->op_count_[3] / Foo_A_ClientEngine::oneway_count);
  while (this->clients_reported_ < ready_clients)
    {
      ++this->clients_reported_;
      TheAppShutdown->client_done ();
    }
}

void
Foo_A_i::gather_stats(Foo_A_Statistics& stats)
{
  for (unsigned i {}; i < 5; ++i)
    {
      stats.actual (i + 1, this->op_count_[i]);
      stats.actual_in_values (i + 1, this->in_values_[i]);
    }
}

