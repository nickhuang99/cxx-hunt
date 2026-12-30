// [stoptoken.concepts]/8 exposition-only stoppable-source (C++26 stop_token concepts):
//   template<class Source> concept stoppable-source = requires(Source& src, const Source csrc){
//     { csrc.get_token() } -> stoppable_token; { csrc.stop_possible() } noexcept -> same_as<bool>;
//     { csrc.stop_requested() } noexcept -> same_as<bool>; { src.request_stop() } -> same_as<bool>; };
// cppreference page does not exist for stoppable-source; it is exposition-only in [stoptoken.concepts].
#include <concepts>
#include <cstdio>
#include <utility>

template <template <class> class> struct check_type_alias_exists;

template <class Token>
concept stoppable_token_x = requires(const Token tok) {
  typename check_type_alias_exists<Token::template callback_type>;
  { tok.stop_requested() } noexcept -> std::same_as<bool>;
  { tok.stop_possible() } noexcept -> std::same_as<bool>;
  { Token(tok) } noexcept;
} && std::copyable<Token> && std::equality_comparable<Token>;

template <class Source>
concept stoppable_source_x = requires(Source& src, const Source csrc) {
  { csrc.get_token() } -> stoppable_token_x;
  { csrc.stop_possible() } noexcept -> std::same_as<bool>;
  { csrc.stop_requested() } noexcept -> std::same_as<bool>;
  { src.request_stop() } -> std::same_as<bool>;
};

// --- model that satisfies the concept ---
struct MyToken {
  int* state = nullptr;
  MyToken() noexcept = default;
  MyToken(const MyToken&) noexcept = default;
  MyToken& operator=(const MyToken&) noexcept = default;
  bool operator==(const MyToken&) const noexcept = default;
  template <class F> using callback_type = F;
  bool stop_requested() const noexcept { return state && *state != 0; }
  bool stop_possible() const noexcept { return state != nullptr; }
};
struct MySource {
  int flag = 0;
  MyToken tok;
  MySource() noexcept { tok.state = &flag; }
  MyToken get_token() const noexcept { return tok; }
  bool stop_possible() const noexcept { return true; }
  bool stop_requested() const noexcept { return flag != 0; }
  bool request_stop() noexcept { if (flag) return false; flag = 1; return true; }
};
// --- negative: no request_stop ---
struct NoReqSrc {
  MyToken tok;
  MyToken get_token() const noexcept { return tok; }
  bool stop_possible() const noexcept { return false; }
  bool stop_requested() const noexcept { return false; }
};

int main() {
  MySource src;
  bool first = src.request_stop();
  bool second = src.request_stop();
  std::printf("model=%d noreq=%d first=%d second=%d requested=%d\n",
              (int)stoppable_source_x<MySource>, (int)stoppable_source_x<NoReqSrc>,
              (int)first, (int)second, (int)src.stop_requested());
}
