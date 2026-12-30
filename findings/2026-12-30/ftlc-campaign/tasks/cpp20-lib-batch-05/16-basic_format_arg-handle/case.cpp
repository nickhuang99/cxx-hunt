// basic_format_arg<Context>::handle (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_arg/handle.html
// Why: type-erases a user-defined type so it can live inside basic_format_arg and be formatted later.
#include <format>
#include <string>
#include <cstdio>

struct Box { int v; };
template <> struct std::formatter<Box> {
  int w = 0;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    while (it != ctx.end() && *it >= '0' && *it <= '9') { w = w * 10 + (*it - '0'); ++it; }
    return it;
  }
  auto format(const Box& b, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "Box[%0*d]", w, b.v);
  }
};

struct Relay {
  bool call = false;
};
template <> struct std::formatter<Relay> {
  bool call = false;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    if (it != ctx.end() && *it == 'c') { call = true; ++it; }
    return it;
  }
  auto format(const Relay&, std::format_context& ctx) const {
    auto a = ctx.arg(1);
    int did = 0;
    std::visit_format_arg([&](auto&& v) {
      using T = std::decay_t<decltype(v)>;
      if constexpr (std::is_same_v<T, std::basic_format_arg<std::format_context>::handle>) {
        did = 1;
        if (call) {
          std::format_parse_context pc("3}");
          v.format(pc, ctx);
        }
      }
    }, a);
    return std::format_to(ctx.out(), "did=%d", did);
  }
};

int main() {
  Box b{5};
  printf("relay=%s\n", std::format("{}", Relay{}).c_str());
  printf("call=%s\n", std::format("{:c}", Relay{}).c_str());
  printf("direct=%s\n", std::format("{:3}", b).c_str());
  int i = 3;
  auto st = std::make_format_args(b, i);
  std::format_args a = st;
  const char* tags[3] = {};
  for (size_t k = 0; k < 3; ++k) {
    std::visit_format_arg([&](auto&& v) {
      using T = std::decay_t<decltype(v)>;
      if constexpr (std::is_same_v<T, std::basic_format_arg<std::format_context>::handle>) tags[k] = "handle";
      else if constexpr (std::is_same_v<T, int>) tags[k] = "int";
      else if constexpr (std::is_same_v<T, std::monostate>) tags[k] = "mono";
    }, a.get(k));
  }
  printf("kinds=%s,%s,%s\n", tags[0], tags[1], tags[2]);
  return 0;
}
