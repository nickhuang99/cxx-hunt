struct S {
  operator int(this const S &) { return 0; }
};

void foo() {
  S s[1];
  for (const int &x : s) {
  }
}
