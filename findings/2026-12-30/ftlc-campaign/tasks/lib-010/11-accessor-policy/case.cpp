#include <mdspan>
#include <cstdio>
int main(){ std::default_accessor<int> a;
  int arr[2] = {5, 6}; printf("%d\n", *a.offset(arr, 1)); }
