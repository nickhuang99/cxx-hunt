// header <functional> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/functional.html
#include <functional>
#include <cstdio>
int main(){ std::plus<int> p; std::function<int(int)> f = std::bind(p, 10, std::placeholders::_1);
  printf("%d\n", f(5)); return 0; }
