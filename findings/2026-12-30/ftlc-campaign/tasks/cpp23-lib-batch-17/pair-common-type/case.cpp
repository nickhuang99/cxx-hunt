// cpp23-lib-batch-17 / common_type<pair> (P2165R4 [pair.helper] utility/pair/common type)
#include <utility>
#include <type_traits>
#include <cstdio>
#include <string>
int main() {
  using CT1 = std::common_type_t<std::pair<int, short>, std::pair<long, int>>;
  static_assert(std::is_same_v<CT1, std::pair<long, int>>);
  using CT2 = std::common_type_t<std::pair<int, int>, std::pair<int, int>>;
  static_assert(std::is_same_v<CT2, std::pair<int, int>>);
  using CT3 = std::common_type_t<std::pair<int, const char*>, std::pair<int, std::string>>;
  static_assert(std::is_same_v<CT3, std::pair<int, std::string>>);
  // negative: mixed pair with non-pair -> no common_type
  bool mixed_ok = std::is_same_v<std::common_type<std::pair<int,int>, int>, std::common_type<std::pair<int,int>, int>>;
  std::printf("ct1=%d ct2=%d ct3=%d mixed_self=%d value=%ld\n",
    (int)std::is_same_v<CT1, std::pair<long,int>>, 1, (int)std::is_same_v<CT3, std::pair<int,std::string>>, (int)mixed_ok,
    std::common_type_t<long, int>(7000000000L));
  std::pair<int, int> p{1, 2}, q{3, 4};
  CT1 c = std::common_type_t<std::pair<int,short>, std::pair<long,int>>(p);
  std::printf("c=%ld,%d\n", c.first, c.second);
  (void)q;
}
