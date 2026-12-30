// [stoptoken.concepts]/1 exposition-only stoppable-callback-for (C++26):
//   template<class CallbackFn, class Token, class Initializer = CallbackFn>
//   concept stoppable-callback-for =
//     invocable<CallbackFn> && constructible_from<CallbackFn, Initializer>
//     && requires { typename stop_callback_for_t<Token, CallbackFn>; }
//     && constructible_from<stop_callback_for_t<Token, CallbackFn>, const Token&, Initializer>;
//   where stop_callback_for_t<T, F> = typename T::template callback_type<F> ([stoptoken], C++26).
// Three-way observable: the concept is testable with a user Token model (the standard
// std::stop_token::callback_type alias is checked separately in probe_std_callback_type.cpp).
#include <concepts>
#include <cstdio>
#include <utility>

struct MyTok;
template <class F>
struct MyHolder {
  F fn{};
  MyHolder() = default;
  template <class Init> requires std::constructible_from<F, Init>
  MyHolder(const MyTok&, Init&& init) : fn(static_cast<Init&&>(init)) {}
};

struct MyTok {
  int* st = nullptr;
  MyTok() noexcept = default;
  MyTok(const MyTok&) noexcept = default;
  MyTok& operator=(const MyTok&) noexcept = default;
  bool operator==(const MyTok&) const noexcept = default;
  template <class F> using callback_type = MyHolder<F>;
  bool stop_requested() const noexcept { return st && *st != 0; }
  bool stop_possible() const noexcept { return st != nullptr; }
};
struct NoCbTok {                       // negative: no callback_type member
  int* st = nullptr;
  NoCbTok() noexcept = default;
  NoCbTok(const NoCbTok&) noexcept = default;
  NoCbTok& operator=(const NoCbTok&) noexcept = default;
  bool operator==(const NoCbTok&) const noexcept = default;
  bool stop_requested() const noexcept { return false; }
  bool stop_possible() const noexcept { return false; }
};

template <class T, class F>
using callback_for_x = typename T::template callback_type<F>;

template <class CallbackFn, class Token, class Initializer = CallbackFn>
concept stoppable_callback_for_x =
  std::invocable<CallbackFn> && std::constructible_from<CallbackFn, Initializer>
  && requires { typename callback_for_x<Token, CallbackFn>; }
  && std::constructible_from<callback_for_x<Token, CallbackFn>, const Token&, Initializer>;

static int hits = 0;
static void fn() { ++hits; }

int main() {
  MyTok t;
  int st = 0; t.st = &st;
  bool pos = stoppable_callback_for_x<void (*)(), MyTok, void (*)()>;
  bool neg_not_invocable = stoppable_callback_for_x<int, MyTok, int>;
  bool neg_bad_init = stoppable_callback_for_x<void (*)(), MyTok, int>;
  bool neg_no_callback_type = stoppable_callback_for_x<void (*)(), NoCbTok, void (*)()>;
  if (pos) { MyHolder<void (*)()> h(t, &fn); h.fn(); }
  std::printf("pos=%d neg_invocable=%d neg_init=%d neg_no_cbt=%d hits=%d\n",
              (int)pos, (int)neg_not_invocable, (int)neg_bad_init, (int)neg_no_callback_type, hits);
}
