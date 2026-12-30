#include <functional>
#include <cstdio>
#include <type_traits>
int main(){
  int called = 0;
  std::copyable_function<void(int)> f = [&](int x){ called += x; };
  std::copyable_function<void(int)> g = f;        // CopyConstructible
  std::copyable_function<void(int)> h;            // empty
  bool empty_h = !h;
  h = f;                                          // CopyAssignable
  f(2); g(3); h(5);
  std::copyable_function<int(int)> m = [](int x){ return x * 2; };
  std::copyable_function<int(int)> mc = m;
  // P2548R6: copyable_function is its own class, NOT an alias of std::function
  printf("called=%d empty=%d val=%d mc=%d\n", called, (int)empty_h, m(20), mc(21));
  printf("same_as_function=%d\n", (int)std::is_same_v<std::copyable_function<void(int)>, std::function<void(int)>>);
}
