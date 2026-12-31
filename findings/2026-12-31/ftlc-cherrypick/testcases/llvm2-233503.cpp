void f() {
  int arr[2] = {1, 2};
  auto [x, y] = arr;
#pragma omp target map(x)
  x++;
}
