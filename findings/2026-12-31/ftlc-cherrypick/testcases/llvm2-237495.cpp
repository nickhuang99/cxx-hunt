struct S {
  S() {}
  int &foo = S().bar;
};
