// neg case ([optional.monadic]/14,17): return type must be the same optional<T> after remove_cvref.
// A cv/ref-qualified std::optional<int>& fallback IS valid. gcc/clang cc=0 print 42, ftlc rejects
// (no matching member function for 'or_else') -> known #1048 part 1.
#include <optional>
#include <cstdio>
int main() {
  std::optional<int> o, fallback(42);
  auto r = o.or_else([&]() -> std::optional<int>& { return fallback; });
  std::printf("%d\n", *r);
}
