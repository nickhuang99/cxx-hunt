// time_point_cast does not participate unless ToDuration is a specialization of std::chrono::duration
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TP = time_point<system_clock, seconds>;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(time_point_cast<int>(std::declval<T>()))>> : std::true_type {};
int main() { printf("tcast_int_valid=%d\n", (int)valid<TP>::value); return 0; }
