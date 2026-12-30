#include <numeric>
#include <cstdio>
#include <limits>
int main(){
  std::printf("%d %d %ld %.2f\n", std::midpoint(2, 4), std::midpoint(-1, 4),
              (long)std::midpoint(2L, 5L), std::midpoint(1.0, 3.0));
  int a = std::numeric_limits<int>::max(), b = a - 1;
  std::printf("%d %d\n", std::midpoint(a, b), std::midpoint(a, 0));
  int arr[4] = {0,1,2,3};
  std::printf("%ld\n", (long)(std::midpoint(&arr[0], &arr[4]) - &arr[0]));
}
