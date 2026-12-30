template <typename T> struct S {};

template <> struct S<int> {
  ~S() = foo();
};

auto bar() {
  return S<int>{};
}
