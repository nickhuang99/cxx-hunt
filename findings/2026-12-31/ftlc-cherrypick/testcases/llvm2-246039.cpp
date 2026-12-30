template <unsigned N> struct B {
  B() = default;
  B(B &&) = default;
  template <unsigned M>
    requires(M < N)
  operator B<M>() && { return {}; }
};

template <class T> constexpr unsigned k = 5;

// B<k<T>> is a non-deduced context: T is deduced from the first argument only,
// then B<7> converts to B<5>.
template <class T> void f(const T &, B<k<T>>) {}

struct L {};

int main() {
  L l;
  B<7> b;
  f(l, static_cast<B<7> &&>(b));  // clang 22, 23: no matching function
}
