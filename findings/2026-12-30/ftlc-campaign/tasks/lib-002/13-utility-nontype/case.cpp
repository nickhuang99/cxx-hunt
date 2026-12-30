#include <utility>
#include <cstdio>
int main(){ constexpr std::nontype_t<3> v;
  printf("%d\n", (int)decltype(v)::value); }
