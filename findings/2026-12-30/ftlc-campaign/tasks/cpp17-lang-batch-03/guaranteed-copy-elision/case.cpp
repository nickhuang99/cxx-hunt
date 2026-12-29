// P0135R1 Guaranteed copy elision (FTM) — C++17
// Reference: cppreference language/copy_elision.html (prvalue semantics); ISO N4659 [class.copy.elision] / [dcl.init]
// Why: prvalues construct directly in the destination, so non-movable types can be returned and bound to references.
#include <iostream>

struct Counter {
  static int ctors;
  static int copies;
  static int moves;
  int id;
  Counter() : id(++ctors) {}
  Counter(const Counter& o) : id(++ctors) { ++copies; (void)o; }
  Counter(Counter&& o) noexcept : id(++ctors) { ++moves; (void)o; }
};
int Counter::ctors = 0;
int Counter::copies = 0;
int Counter::moves = 0;

Counter make() { return Counter(); }

struct NoCopy {
  int v;
  NoCopy() : v(1) {}
  NoCopy(const NoCopy&) = delete;
  NoCopy(NoCopy&&) = delete;
};

NoCopy make_nc() { return NoCopy(); }

int main() {
  Counter c = make();             // C++17: constructed directly into c
  Counter d = Counter();          // direct prvalue
  NoCopy nc = make_nc();          // would be ill-formed pre-C++17 (no move ctor)
  const NoCopy& rc = make_nc();   // temporary materialized for reference binding
  std::cout << "ctors=" << Counter::ctors << " copies=" << Counter::copies
            << " moves=" << Counter::moves << " v=" << nc.v << ' ' << rc.v << '\n';
  return 0;
}
