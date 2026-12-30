#include <meta>
using namespace std::meta;

template<typename T>
struct TS {
  template<typename TT>
  using U = int;
};

static_assert (template_of (^^TS<int>::U<int>) == ^^TS<int>::U);
