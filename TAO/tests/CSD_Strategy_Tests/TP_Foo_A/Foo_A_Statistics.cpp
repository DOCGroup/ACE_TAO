#include "Foo_A_Statistics.h"
#include "Foo_A_ClientEngine.h"
#include "ace/Log_Msg.h"

Foo_A_Statistics::Foo_A_Statistics(unsigned num_clients)
: num_clients_ (num_clients)
{
  for (unsigned i = 0; i < 5; i++)
    {
      this->expected_[i] = 0;
      this->actual_[i] = 0;
    }
}

void
Foo_A_Statistics::expected(unsigned op_num, unsigned count)
{
  this->expected_[op_num-1] = count * this->num_clients_;
}

void
Foo_A_Statistics::actual(unsigned op_num, unsigned count)
{
  this->actual_[op_num-1] += count;
}

void
Foo_A_Statistics::actual_in_values(unsigned op_num, LongVector lv)
{
  size_t const sz = lv.size();
  for (size_t i = 0; i < sz; ++i)
    {
      this->actual_in_values_[op_num-1].push_back (lv[i]);
    }
}

bool
Foo_A_Statistics::actual_vs_expected()
{
  Foo_A_Statistics stats (1);
  Foo_A_ClientEngine::expected_results (stats);

  for (unsigned i = 0; i < 5; ++i)
    {
      if (this->expected_[i] != this->actual_[i])
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("(%P|%t) Foo_A op%u call count: expected %u, actual %u (%u clients)\n"),
                      i + 1, this->expected_[i], this->actual_[i], this->num_clients_));
          return false;
        }

      // Verify the "in" values.
      // Skip op1/op5 since they do not have any "in" values.
      if (i % 5 == 0 || i % 5 == 4)
        {
          continue;
        }

      unsigned const actual_size
        = this->actual_in_values_[i].size ();
      unsigned const expected_size
        = this->num_clients_ * stats.expected_[i];
      if (actual_size != expected_size)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("(%P|%t) Foo_A op%u input count: expected %u, actual %u\n"),
                      i + 1, expected_size, actual_size));
          return false;
        }
      sort (this->actual_in_values_[i]);

      for (unsigned j = 0; j < actual_size - 1; ++j)
        {
          if (this->actual_in_values_[i][j] != this->actual_in_values_[i][j + 1] - 1)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) Foo_A op%u sorted inputs at indexes %u and %u are ")
                          ACE_INT32_FORMAT_SPECIFIER ACE_TEXT (" and ") ACE_INT32_FORMAT_SPECIFIER
                          ACE_TEXT ("; expected consecutive values\n"),
                          i + 1, j, j + 1, this->actual_in_values_[i][j], this->actual_in_values_[i][j + 1]));
              return false;
            }
        }
    }
  return true;
}

