struct S {
  __declspec(property(get = Get)) int foo;
  void Get() {}
};

void bar() {
  S s;
  s.foo++;
}
