#include "tao/Storable_Base.h"
#include "tao/Storable_Factory.h"

#include "tao/orbconf.h"
#include /**/ "tao/Version.h"
#include /**/ "tao/Versioned_Namespace.h"

#include <array>
#include <memory>
#include <string>

class Savable_Exception
{
};

/// A simple class to use for testing whose contents
/// are to be persisted. It has attributes for each basic
/// type that can be saved.
/// There are two attributes for each type so that
/// one process can write one attribute of the same
/// type while another process reads another attribute
/// of the same type.
class Savable
{
 public:
  explicit Savable (TAO::Storable_Factory & storable_factory);

  ~Savable ();

  void string_set (int index, std::string const &s);
  std::string const & string_get (int index);

  void int_set (int index, int i);
  int int_get (int index);

  void unsigned_int_set (int index, unsigned int ui);
  unsigned int unsigned_int_get (int index);

  void bytes_set (int index, int size, char * bytes);
  int bytes_get (int index, char * bytes);

  bool is_loaded_from_stream ();

 private:
  TAO::Storable_Factory & storable_factory_;
  bool loaded_from_stream_;
  time_t last_changed_;
  void read (TAO::Storable_Base & stream);
  void write (TAO::Storable_Base & stream);

  std::string string_[2];
  int i_[2];
  unsigned int ui_[2];

  static constexpr int bytes_size_max = 128;
  int bytes_size_[2];
  std::array<std::unique_ptr<char[]>, 2> bytes_;

  friend class Savable_File_Guard;
};

