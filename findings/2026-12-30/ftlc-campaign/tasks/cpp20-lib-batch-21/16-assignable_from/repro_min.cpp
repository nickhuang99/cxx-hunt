#include <concepts>
#include <cstdio>
struct VA { VA& operator=(const volatile VA&) { return *this; } };
int main() {
  printf("is_assignable=%d assignable_from=%d\n",
         (int)std::is_assignable_v<VA&, VA>, (int)std::assignable_from<VA&, VA>);
}
