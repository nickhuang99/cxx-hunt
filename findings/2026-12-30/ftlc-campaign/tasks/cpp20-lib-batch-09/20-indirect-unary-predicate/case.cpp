// indirect_unary_predicate: predicate<F&, indirect-value-t<I>> && predicate<F&, iter_reference_t<I>>
#include <iterator>
#include <concepts>
#include <vector>
#include <functional>
#include <cstdio>
struct IsEven { bool operator()(int x) const { return x % 2 == 0; } };
struct ReturnsInt { int operator()(int x) const { return x; } };          // int IS boolean-testable
struct ReturnsVoid { void operator()(int) const {} };                      // not a predicate
struct ExplicitBool {
  struct B { explicit operator bool() const { return true; } };
  B operator()(int) const { return {}; }                                   // not convertible_to<bool>
};
struct NonCopyable {
  NonCopyable() = default; NonCopyable(const NonCopyable&) = delete;
  bool operator()(int x) const { return x > 0; }
};
int main(){
  std::vector<int> v = {2, 4};
  std::printf("even_v=%d even_ptr=%d retint=%d retvoid=%d expbool=%d noncopy=%d less=%d\n",
    (int)std::indirect_unary_predicate<IsEven, std::vector<int>::iterator>,
    (int)std::indirect_unary_predicate<IsEven, int*>,
    (int)std::indirect_unary_predicate<ReturnsInt, int*>,
    (int)std::indirect_unary_predicate<ReturnsVoid, int*>,
    (int)std::indirect_unary_predicate<ExplicitBool, int*>,
    (int)std::indirect_unary_predicate<NonCopyable, int*>,
    (int)std::indirect_unary_predicate<std::less<int>, int*>);
  static_assert(std::indirect_unary_predicate<IsEven, int*>);
  static_assert(std::indirect_unary_predicate<ReturnsInt, int*>);
  static_assert(!std::indirect_unary_predicate<ReturnsVoid, int*>);
  static_assert(!std::indirect_unary_predicate<NonCopyable, int*>);
  std::printf("r=%d\n", (int)IsEven{}(*v.begin()));
  return 0;
}
