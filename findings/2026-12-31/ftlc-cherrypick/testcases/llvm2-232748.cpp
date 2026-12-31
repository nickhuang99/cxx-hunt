constexpr int n = 4;
int f() {
  struct S { int test : n; } s1;
  constexpr int not_n = 14;
  struct S { int test : not_n; } s2;
  return 12;
}

int main() {
  return f();
}
