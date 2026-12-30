// execution::sequenced_policy / parallel_policy / parallel_unsequenced_policy (C++17 P0024R2)
// why: the tag class types that is_execution_policy reports and algorithms overload on.
#include <execution>
#include <cstdio>
#include <type_traits>
int main(){
  using namespace std;
  printf("distinct=%d,%d,%d\n",
    (int)is_same<execution::sequenced_policy, execution::parallel_policy>::value,
    (int)is_same<execution::parallel_policy, execution::parallel_unsequenced_policy>::value,
    (int)is_same<execution::sequenced_policy, execution::parallel_unsequenced_policy>::value);
  printf("trait=%d,%d,%d\n",
    (int)is_execution_policy<execution::sequenced_policy>::value,
    (int)is_execution_policy<execution::parallel_policy>::value,
    (int)is_execution_policy<execution::parallel_unsequenced_policy>::value);
  return 0;
}
