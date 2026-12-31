#include <algorithm>
#include <utility>
#include <cstdio>
int main(){ int a=1,b=2; std::swap(a,b);
  int arr[2]{3,4}; std::swap(arr[0], arr[1]);
  std::printf("%d %d %d %d\n", a, b, arr[0], arr[1]); }
