#include "util.h"
#include "stats.h"

class Client_Parameters {
public:
  Client_Parameters(int);

  Client_Parameters (Client_Parameters const &) = delete;
  Client_Parameters (Client_Parameters &&) = delete;
  Client_Parameters &operator= (Client_Parameters const &) = delete;
  Client_Parameters &operator= (Client_Parameters &&) = delete;
  URL *url;
  static Stats *stats;
  static int tcp_nodelay;
  static int sockbufsiz;
  int id;
};
