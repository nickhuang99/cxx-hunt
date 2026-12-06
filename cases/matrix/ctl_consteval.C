// 对照：consteval + 别名模板，但调用点在定义之后（合法顺序）。
// 与 h3mtxt-opv 只差一个"调用先于定义"，用来证明 h3mtxt 的红是顺序问题不是 consteval 本身。
#include <type_traits>
template <typename T> struct Obj {
  template <typename U> static consteval bool ok() { return sizeof(U) <= 8; }
  using Alt = std::conditional_t<ok<T>(), int, long>;
  Alt impl_;
};
int main() { Obj<int> o{1}; return o.impl_; }
