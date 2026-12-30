// [stoptoken.concepts] exposition-only stoppable-source (C++26) — second probe:
// observable model on an actual std::stop_source + std::stop_token (both C++20 APIs,
// present in every standard library) plus the [stoptoken.concepts] requirements-checked
// without the C++26 callback_type member (absent in libstdc++16 / libstdc++11).
#include <stop_token>
#include <concepts>
#include <cstdio>
template <class Token>
concept basic_token = std::copyable<Token> && std::equality_comparable<Token> &&
  requires(const Token tok) {
    { tok.stop_requested() } noexcept -> std::same_as<bool>;
    { tok.stop_possible() } noexcept -> std::same_as<bool>;
  };
template <class Source>
concept source_core = requires(Source& src, const Source csrc) {
  { csrc.get_token() } -> basic_token;
  { csrc.stop_possible() } noexcept -> std::same_as<bool>;
  { csrc.stop_requested() } noexcept -> std::same_as<bool>;
  { src.request_stop() } -> std::same_as<bool>;
};
int main() {
  std::stop_source s;
  std::stop_token t = s.get_token();
  bool before_possible = t.stop_possible();
  bool first = s.request_stop();
  bool second = s.request_stop();
  std::printf("concept=%d token_iface=%d before_possible=%d first=%d second=%d requested=%d\n",
              (int)source_core<std::stop_source>, (int)basic_token<std::stop_token>,
              (int)before_possible, (int)first, (int)second, (int)s.stop_requested());
  (void)t;
}
