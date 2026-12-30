#include <cstdio>
#include <stdexcept>
int attempts = 0;
int& get() {
  static int v = []() -> int { ++attempts; if (attempts < 2) throw std::runtime_error("x"); return 77; }();
  return v;
}
struct S { static int& one() { static int x = 10; return x; } };
template<class T> int& tstat() { static int x = 0; return x; }
int main(){
  int a = -1;
  try { a = get(); } catch (const std::exception& e) { printf("caught %d\n", attempts); }
  int b = get();
  printf("a=%d b=%d attempts=%d\n", a, b, attempts);
  S::one()++; tstat<int>() = 5; tstat<double>() = 6;
  printf("s=%d %d %d\n", S::one(), tstat<int>(), tstat<double>());
  return 0;
}
