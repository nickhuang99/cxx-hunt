// execution::seq / par / par_unseq / unseq (C++17 P0024R2; unseq is C++20 P1001R2)
// why: the global constexpr policy objects are the arguments users pass to the parallel overloads.
#include <execution>
#include <cstdio>
#include <type_traits>
int main(){
  using namespace std;
  printf("seq=%d par=%d pun=%d unseq=%d\n",
    (int)is_same<decltype(execution::seq), const execution::sequenced_policy>::value,
    (int)is_same<decltype(execution::par), const execution::parallel_policy>::value,
    (int)is_same<decltype(execution::par_unseq), const execution::parallel_unsequenced_policy>::value,
    (int)is_same<decltype(execution::unseq), const execution::unsequenced_policy>::value);
  return 0;
}
