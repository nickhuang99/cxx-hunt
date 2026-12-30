#include <type_traits>
#include <cstdio>
int main() { int x = 1; auto a = [&]{}; auto b = [=]{}; auto c = [&x]{}; auto d = []{};
  std::printf("[&]=%d [=]=%d [&x]=%d []=%d\n",
    (int)std::is_convertible_v<decltype(a), void(*)()>, (int)std::is_convertible_v<decltype(b), void(*)()>,
    (int)std::is_convertible_v<decltype(c), void(*)()>, (int)std::is_convertible_v<decltype(d), void(*)()>);
  (void)x; }
