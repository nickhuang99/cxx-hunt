#include <functional>
#include <iostream>
#include <string>
int main() {
  std::function<int(int)> f = [](int x) { return x * 3; };
  int (*p)(int) = *f.target<int(*)(int)>();
  (void)p;
  bool has = f.target_type() != typeid(void);
  std::cout << f(4) << " " << has << "\n";
  return (f(4) == 12 && has) ? 0 : 1;
}
