#include <chrono>
#include <cstdio>
using namespace std::chrono;
struct src_clock {
  using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<src_clock>;
  static constexpr bool is_steady=false;
  static time_point now() noexcept { return {}; }
  template<class D> static std::chrono::time_point<system_clock,D> to_sys(const std::chrono::time_point<src_clock,D>&){return {};}
  template<class D> static std::chrono::time_point<utc_clock,D> to_utc(const std::chrono::time_point<src_clock,D>&){return {};}
};
struct dst_clock {
  using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<dst_clock>;
  static constexpr bool is_steady=false;
  static time_point now() noexcept { return {}; }
  template<class D> static std::chrono::time_point<dst_clock,D> from_sys(const std::chrono::time_point<system_clock,D>&){return {};}
  template<class D> static std::chrono::time_point<dst_clock,D> from_utc(const std::chrono::time_point<utc_clock,D>&){return {};}
};
int main(){
  auto t = src_clock::now();
  auto x = clock_cast<dst_clock>(t);  // both paths well-formed => program ill-formed [time.clock.cast]
  std::printf("%lld\n",(long long)x.time_since_epoch().count());
}
