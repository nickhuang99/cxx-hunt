#include <chrono>
#include <cstdio>
#include <sstream>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
static_assert(!is_clock_v<local_t>);
static_assert(std::is_same_v<local_seconds, time_point<local_t, seconds>>);
int main(){
  local_seconds ls{seconds{3600}};
  local_days ld{days{19797}};                 // 2024-03-15
  auto d = floor<days>(ls);
  std::printf("ls=%lld d=%lld ld=%lld\n",(long long)ls.time_since_epoch().count(),(long long)d.time_since_epoch().count(),(long long)ld.time_since_epoch().count());
  std::ostringstream os; os << ld;
  std::printf("stream=%s\n", os.str().c_str());
  local_days ld2 = ld + days{1};
  std::printf("plus=%lld diff=%lld\n",(long long)ld2.time_since_epoch().count(),(long long)(ld2-ld).count());
  return 0;
}
