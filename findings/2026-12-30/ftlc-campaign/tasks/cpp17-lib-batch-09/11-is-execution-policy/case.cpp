// std::is_execution_policy (C++17, P0024R2, [execpol.type])
// why: SFINAE-friendly trait so an algorithm overload can dispatch on execution-policy arguments.
#include <execution>
#include <cstdio>
#include <type_traits>
int main(){
  using namespace std;
  printf("seq=%d par=%d pun=%d int=%d cv=%d\n",
    (int)is_execution_policy_v<execution::sequenced_policy>,
    (int)is_execution_policy_v<execution::parallel_policy>,
    (int)is_execution_policy_v<execution::parallel_unsequenced_policy>,
    (int)is_execution_policy_v<int>,
    (int)is_execution_policy_v<const execution::sequenced_policy>);
  static_assert(is_execution_policy<execution::parallel_policy>::value, "");
  static_assert(!is_execution_policy<int>::value, "");
  return 0;
}
