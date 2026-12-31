#include <cstdio>
#include <type_traits>
template <class...> using void_t = void;
template <class T> T &&declval();
template <class T> struct sz { static constexpr unsigned long v = sizeof(T); };
template <> struct sz<void> { static constexpr unsigned long v = 0; };
template <class, class = void_t<>> struct a { static void show(int d) { std::printf("depth %d: primary\n", d); } };
template <class b>
struct a<b, void_t<decltype(declval<b>()())>> {
  using R = decltype(declval<b>()());
  static void show(int d) {
    std::printf("depth %d: spec void=%d sz=%lu\n", d, (int)std::is_void<R>::value, sz<R>::v);
  }
};
static int depth = 0;
template <typename c> auto curry(c e) {
  a<decltype(e)>::show(depth++);
  return [e(e)](auto...) {
    curry([](auto...) -> decltype(e) { throw 0; });
  };
}
int main() {
  int x = 7; long y = 9;
  auto f = [x, y] { return x; };
  curry(f)();
  std::printf("sizeof f=%lu\n", (unsigned long)sizeof(f));
  return 0;
}
