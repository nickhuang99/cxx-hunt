// N3656 — std::make_unique (C++14): factory for unique_ptr (single object, array with size,
// value-initialized array), avoids raw new.
#include <memory>
#include <cstdio>
#include <string>
#include <utility>

struct S {
  int a;
  double b;
  S(int a_, double b_) : a(a_), b(b_) {}
  S(const S&) = delete;
  S& operator=(const S&) = delete;
};

int main() {
  auto p = std::make_unique<S>(1, 2.5);
  static_assert(std::is_same<decltype(p), std::unique_ptr<S>>::value, "make_unique<T> returns unique_ptr<T>");

  auto pi = std::make_unique<int>(42);
  auto ps = std::make_unique<std::string>(3, 'x');  // forwarded args to the constructor

  auto uptr = std::make_unique<std::unique_ptr<int>>(new int(7));  // move-only payload
  bool move_only_ok = (**uptr == 7);

  auto arr = std::make_unique<int[]>(4);  // value-initialized to zero
  static_assert(std::is_same<decltype(arr), std::unique_ptr<int[]>>::value, "array overload");
  bool zeros = arr[0] == 0 && arr[1] == 0 && arr[2] == 0 && arr[3] == 0;
  arr[2] = 9;

  // make_unique<T[]>(n) requires value-initialization -> unique_ptr<int[]> p = make_unique<int[]>(4);
  // C++14 has NO make_unique<T[]>() (no-argument array form was added in C++20 P0674R1).

  // ownership can be released/moved
  auto moved = std::move(p);
  bool moved_ok = (moved->a == 1) && (p == nullptr);

  std::printf("a=%d b=%.1f pi=%d ps=%s mo=%d zeros=%d arr2=%d moved=%d\n", moved->a, moved->b, *pi,
              ps->c_str(), (int)move_only_ok, (int)zeros, arr[2], (int)moved_ok);
  return 0;
}
