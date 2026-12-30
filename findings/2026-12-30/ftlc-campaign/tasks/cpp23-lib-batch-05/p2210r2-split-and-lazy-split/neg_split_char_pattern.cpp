// P2210R2 negative probe: split_view's class template is constrained
// (`forward_range<V> && forward_range<Pattern> ...`); a bare char is NOT a range,
// so split_view<string_view, char> is ill-formed. gcc 16.2 / clang 23 reject the
// instantiation at the type level; see issue-draft.md (ftlc accepts).
#include <ranges>
#include <string_view>
using V = std::ranges::split_view<std::string_view, char>;
int main(){ return sizeof(V) > 0 ? 0 : 1; }
