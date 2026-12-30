// minimal repro: round<int>(seconds) must NOT participate in overload resolution
// ([time.duration.cast] / cppreference chrono/duration/round: "does not participate unless ToDuration is a
// specialization of std::chrono::duration").
// gcc 16.2.0 / clang 23.1.7: the detection idiom below prints round_int_valid=0
// ftlc 0.5.5:                  prints round_int_valid=1
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(round<int>(std::declval<T>()))>> : std::true_type {};
int main() { printf("round_int_valid=%d\n", (int)valid<seconds>::value); }
