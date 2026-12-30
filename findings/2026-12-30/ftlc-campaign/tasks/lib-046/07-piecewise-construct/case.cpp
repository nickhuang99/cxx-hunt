// std::piecewise_construct (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/piecewise_construct.html
#include <utility>
#include <tuple>
#include <string>
#include <cstdio>
int main(){ std::pair<std::string, int> p(std::piecewise_construct, std::forward_as_tuple(2, 'a'), std::forward_as_tuple(7));
  printf("%s %d\n", p.first.c_str(), p.second); return 0; }
