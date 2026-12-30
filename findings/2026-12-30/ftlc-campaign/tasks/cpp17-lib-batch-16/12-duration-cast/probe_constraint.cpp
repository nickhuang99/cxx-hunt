// duration_cast does not participate unless ToDuration is a specialization of std::chrono::duration
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(duration_cast<int>(std::declval<T>()))>> : std::true_type {};
int main() { printf("dcast_int_valid=%d\n", (int)valid<seconds>::value); return 0; }
