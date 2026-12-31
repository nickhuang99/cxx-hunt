constexpr int n = 4;
void f() {
  struct S { int arr[n]; } s1;
  constexpr int not_n = 4;
  struct S { int arr[not_n]; } s2;
}
