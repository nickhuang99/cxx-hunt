// DUPLICATE of lib-081/02-header (same page 'header', re-run in this batch)

// header — C++ Standard Library headers: a C++11 core set must all be includable
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <random>
#include <ratio>
#include <regex>
#include <set>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>
int main(){
  std::vector<int> v{1,2,3}; std::array<int,3> a{{4,5,6}};
  std::printf("sum=%d a0=%d sz=%zu\n", v[0]+v[2], a[0], std::tuple_size<decltype(a)>::value);
  std::printf("headers-ok=%d c++11=%ld\n", 1, (long)__cplusplus);
  return 0;
}
