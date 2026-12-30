#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
struct my_clock { using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<my_clock>; static constexpr bool is_steady=false; static time_point now() noexcept { return {}; } };
struct no_now { using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<no_now>; static constexpr bool is_steady=false; };
static_assert(is_clock_v<system_clock>);
static_assert(is_clock_v<steady_clock>);
static_assert(is_clock_v<utc_clock> && is_clock_v<tai_clock> && is_clock_v<gps_clock> && is_clock_v<file_clock>);
static_assert(is_clock_v<my_clock>);
static_assert(!is_clock_v<no_now>);
static_assert(!is_clock_v<int>);
static_assert(!is_clock_v<duration<int,std::exa>>);
static_assert(!is_clock_v<local_t>);
int main(){
  std::printf("%d %d %d %d %d %d\n",(int)is_clock_v<system_clock>,(int)is_clock_v<utc_clock>,(int)is_clock_v<my_clock>,(int)is_clock_v<no_now>,(int)is_clock_v<int>,(int)is_clock_v<local_t>);
  return 0;
}
