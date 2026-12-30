// minimal repro: time_point_cast<int>(time_point<...>) must NOT participate in overload resolution
// ([time.point.cast]/1 / cppreference chrono/time_point/time_point_cast: "participates only if
// ToDuration is a specialization of std::chrono::duration").
// gcc 16.2.0 / clang 23.1.7: prints tcast_int_valid=0 | ftlc 0.5.5: prints tcast_int_valid=1
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TP = time_point<system_clock, seconds>;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(time_point_cast<int>(std::declval<T>()))>> : std::true_type {};
int main() { printf("tcast_int_valid=%d\n", (int)valid<TP>::value); }
