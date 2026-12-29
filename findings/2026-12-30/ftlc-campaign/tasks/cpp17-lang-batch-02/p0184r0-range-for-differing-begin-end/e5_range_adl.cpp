#include <cstdio>
namespace ns {
struct It { int i; int operator*() const { return i; } bool operator!=(int e) const { return i != e; } It& operator++(){ ++i; return *this; } };
struct R { int a=0,b=0; };
It begin(R r) { return It{r.a}; }
int end(R r) { return r.b; }     // different type, found by ADL
}
int main(){ int s=0; ns::R r{1,5}; for (int x : r) { s += x; } for (int x : ns::R{0,4}) s += x;
  std::printf("s=%d\n", s); return 0; }
