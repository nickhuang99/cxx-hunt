template <typename... T> auto foo() {
  using P = int (*)(int(... pack)[sizeof(sizeof(T))][]());
}

using a = decltype(foo<float, float>());
