// P3247R2 Deprecating std::is_trivial and std::is_trivial_v (C++26; deprecation only)
#include <type_traits>
#include <cstdio>
struct T {};
struct NonTrivial { NonTrivial() {} };
int main() {
  std::printf("%d %d %d %d\n", (int)std::is_trivial_v<T>, (int)std::is_trivial<T>::value,
              (int)std::is_trivial_v<int>, (int)std::is_trivial_v<NonTrivial>);
}
