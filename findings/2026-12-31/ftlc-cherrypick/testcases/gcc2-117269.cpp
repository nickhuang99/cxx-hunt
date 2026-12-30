constexpr auto Make(int x) {
  return [x]{ return x; };
}
template <auto> struct S {};
S<Make(1)> s;
