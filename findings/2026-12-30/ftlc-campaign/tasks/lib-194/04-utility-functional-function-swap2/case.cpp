#include <functional>
#include <iostream>
int main() {
  std::function<int(int)> a = [](int x) { return x + 1; };
  std::function<int(int)> b = [](int x) { return x + 2; };
  a.swap(b);
  std::cout << a(1) << " " << b(1) << "\n";
  return (a(1) == 3 && b(1) == 2) ? 0 : 1;
}
