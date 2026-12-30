template <class T> struct S {
  T v{};
  constexpr S() {}
  constexpr S(const S &);
};
template <class T> constexpr S<T>::S(const S &) = default;

const S<int> &ref() noexcept;

static_assert(!noexcept(S<int>(ref())), "before the use"); // OK
inline S<int> use(const S<int> &s) { return s; }
static_assert(!noexcept(S<int>(ref())), "after the use");  // clang: fails
