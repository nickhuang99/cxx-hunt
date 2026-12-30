// basic_format_arg<Context>::handle representation + use (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_arg/handle.html
// Why: the handle is the type-erased shape a program-defined formatted argument takes
// inside basic_format_arg; it is TriviallyCopyable and stores pointer + function pointer.
#include <format>
#include <type_traits>
#include <string>
#include <cstdio>

using H = std::basic_format_arg<std::format_context>::handle;
static_assert(std::is_trivially_copyable_v<H>, "handle is TriviallyCopyable");

struct Val { int n; };
template <> struct std::formatter<Val> {
  constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
  auto format(const Val& v, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "Val(%d)", v.n);
  }
};

struct Forward {
  bool go = false;
};
template <> struct std::formatter<Forward> {
  bool go = false;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    if (it != ctx.end() && *it == 'g') { go = true; ++it; }
    return it;
  }
  auto format(const Forward&, std::format_context& ctx) const {
    auto a = ctx.arg(1);
    std::visit_format_arg([&](auto&& v) {
      using T = std::decay_t<decltype(v)>;
      if constexpr (std::is_same_v<T, H>) {
        if (go) { std::format_parse_context pc("}"); v.format(pc, ctx); }
      }
    }, a);
    return ctx.out();
  }
};

int main() {
  printf("size=%zu ptrs=%d\n", sizeof(H), (int)(sizeof(H) == 2 * sizeof(void*)));
  Val v{9};
  printf("fmt=%s\n", std::format("[{}]", v).c_str());
  printf("fwd=%s\n", std::format("{}", Forward{}).c_str());
  printf("go=%s\n", std::format("{:g}", Forward{}).c_str());
  return 0;
}
