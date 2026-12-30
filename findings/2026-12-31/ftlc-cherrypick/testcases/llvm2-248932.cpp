template <typename... T> struct S {
  using foo = struct {
    template <typename T> using Bar = S<T>::foo;
    baz() {
      struct Bar<int>
