// execution::sequenced_policy / parallel_policy / parallel_unsequenced_policy /
// unsequenced_policy classes as values (C++17; unsequenced_policy is C++20 P1001R2).
// why: users may construct their own policy objects of these (empty) class types and pass them.
#include <execution>
#include <algorithm>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::execution::sequenced_policy p1{};
  std::execution::parallel_policy p2{};
  std::execution::parallel_unsequenced_policy p3{};
  std::execution::unsequenced_policy p4{};
  printf("traits=%d%d%d%d sizes=%d,%d\n",
    (int)std::is_execution_policy<decltype(p1)>::value,
    (int)std::is_execution_policy<decltype(p2)>::value,
    (int)std::is_execution_policy<decltype(p3)>::value,
    (int)std::is_execution_policy<decltype(p4)>::value,
    (int)sizeof(p1), (int)sizeof(p2));
  std::vector<int> v{3,1,2};
  std::sort(p1, v.begin(), v.end());
  int s = 0;
  std::for_each(p2, v.begin(), v.end(), [&](int x){ s += x; });
  printf("v=%d,%d,%d s=%d\n", v[0],v[1],v[2],s);
  return 0;
}
