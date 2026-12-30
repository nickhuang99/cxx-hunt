// edge probe: duration arithmetic/comparison operators + time_point min/max all constexpr in C++17
#include <chrono>
#include <cstdio>
#include <ratio>
using namespace std::chrono;
constexpr seconds a(5), b(3);
constexpr auto sum = a + b; constexpr auto diff = a - b;
constexpr auto neg = -a; constexpr auto inc = ++seconds(a);  // C++14 constexpr mutating? no: constexpr on local
constexpr auto mod = a % b;
constexpr auto dmin = duration<double>::min();
constexpr auto dmax = duration<double>::max();
constexpr auto tpmin = time_point<system_clock>::min();
constexpr auto tpmax = time_point<system_clock>::max();
static_assert(sum.count()==8 && diff.count()==2 && neg.count()==-5 && mod.count()==2, "arith");
static_assert(a > b && b < a && a >= a && a != b, "cmp");
static_assert(dmin < dmax && tpmin < tpmax, "minmax");
static_assert(duration_cast<milliseconds>(seconds(2)).count() == 2000, "cast");
static_assert(duration_cast<seconds>(milliseconds(1999)).count() == 1, "trunc pos");
static_assert(duration_cast<seconds>(milliseconds(-1999)).count() == -1, "trunc neg");
static_assert(2 * seconds(3) == seconds(6), "scalar mul");
int main(){ std::printf("%lld %lld\n", (long long)sum.count(), (long long)duration_cast<seconds>(milliseconds(2500)).count()); return 0; }
