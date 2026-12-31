constexpr int n = 4;
int f() {
  struct S { int test : n; } s1;
  constexpr int not_n = 4;
  struct S { int test : not_n; } s2;
  return s2.arr[0];
}

int main() {
  return f();
}
