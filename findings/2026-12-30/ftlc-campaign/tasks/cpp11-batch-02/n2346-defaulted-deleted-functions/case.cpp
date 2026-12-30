// N2346 Defaulted and deleted functions — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <type_traits>

// non-copyable value type (the classic = delete motivation)
struct NonCopyable {
  int v;
  NonCopyable(int x) : v(x) {}
  NonCopyable(const NonCopyable&) = delete;
  NonCopyable& operator=(const NonCopyable&) = delete;
  NonCopyable(NonCopyable&& o) : v(o.v) { o.v = -1; }
  NonCopyable& operator=(NonCopyable&& o) { v = o.v; o.v = -2; return *this; }
};

// defaulted, out-of-line definition
struct DefOut { int v; DefOut(); DefOut(const DefOut&); };
DefOut::DefOut() = default;
DefOut::DefOut(const DefOut&) = default;

// defaulted on first declaration: keeps the type trivially copyable
struct Triv { int x; double y; };
struct TrivExplicit { int x; double y; TrivExplicit() = default; TrivExplicit(const TrivExplicit&) = default; };

// deleted free function blocks an otherwise-converting overload
void only_int(int) { printf("only_int(int)\n"); }
void only_int(double) = delete;

// deleted function may still participate and be preferred by overload resolution
struct Base { virtual ~Base() = default; virtual int kind() const { return 1; } };

int main() {
  NonCopyable a(5);
  NonCopyable b(static_cast<NonCopyable&&>(a));
  printf("a.v=%d b.v=%d\n", a.v, b.v);

  DefOut d; d.v = 9;
  DefOut d2 = d;
  printf("d=%d d2=%d triv_copyable=%d,%d trivial=%d,%d\n", d.v, d2.v,
         (int)std::is_trivially_copyable<Triv>::value,
         (int)std::is_trivially_copyable<TrivExplicit>::value,
         (int)std::is_trivial<Triv>::value,
         (int)std::is_trivial<TrivExplicit>::value);
  only_int(1);
  Base base;
  printf("kind=%d\n", base.kind());
  return 0;
}
