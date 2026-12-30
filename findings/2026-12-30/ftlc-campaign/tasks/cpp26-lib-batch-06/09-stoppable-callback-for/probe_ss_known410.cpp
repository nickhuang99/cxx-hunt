// probe ONLY (not the verdict case): static_assert(type-trait over an UNDECLARED std name).
// gcc/clang reject at the name lookup; ftlc 0.5.5 accepts silently (known #410 family:
// Parser::static_assertion() parses the condition inside softly() and drops the lookup error).
#include <stop_token>
#include <type_traits>
static_assert(std::is_same_v<std::inplace_stop_token, std::inplace_stop_token>);
int main() {}
