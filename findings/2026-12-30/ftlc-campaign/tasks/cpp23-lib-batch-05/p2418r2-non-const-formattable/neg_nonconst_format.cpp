// P2418R2/LWG3636 negative probe: formatter::format is called on a const formatter.
// A non-const member format() must be rejected at compile time (gcc/clang reject; see issue-draft.md).
#include <format>
#include <cstdio>
#include <string>
struct NV { int v; };
template<> struct std::formatter<NV, char> {
  constexpr auto parse(std::format_parse_context& ctx){ return ctx.begin(); }
  auto format(NV& x, std::format_context& ctx) { return std::format_to(ctx.out(), "{}", x.v); } // non-const
};
int main(){ NV x{7}; std::string s = std::format("{}", x); printf("[%s]\n", s.c_str()); }
