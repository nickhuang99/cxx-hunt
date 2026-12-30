#include <memory>
#include <cstdio>
// P2590R2 (DR20): explicit lifetime management std::start_lifetime_as / start_lifetime_as_array
struct T { int a; double b; };
int main(){
  alignas(T) unsigned char buf[sizeof(T)];
  T* p = std::start_lifetime_as<T>(buf);
  p->a = 5; p->b = 2.5;
  std::printf("%d %.1f\n", p->a, p->b);
  alignas(int) unsigned char ab[3*sizeof(int)];
  int* q = std::start_lifetime_as_array<int>(ab, 3);
  q[2] = 7; std::printf("%d\n", q[2]);
}
