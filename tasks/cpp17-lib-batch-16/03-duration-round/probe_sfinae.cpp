// "round" does not participate in overload resolution unless ToDuration is a specialization of
// std::chrono::duration ([time.duration.cast] / cppreference). A detection idiom must see it as invalid.
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(round<int>(std::declval<T>()))>> : std::true_type {};
int main() {
  printf("round_int_valid=%d\n", (int)valid<seconds>::value);
  return 0;
}
