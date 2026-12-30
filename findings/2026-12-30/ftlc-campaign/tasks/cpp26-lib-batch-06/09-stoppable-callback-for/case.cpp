// [stoptoken.concepts]/1 exposition-only stoppable-callback-for (C++26) and [stopcallback]/3:
//   For StopToken = std::stop_token, stop_callback_for_t<stop_token, CallbackFn> is
//   std::stop_callback<CallbackFn>, whose constructors are constrained (via
//   stoppable-callback-for) on constructible_from<CallbackFn, Initializer>.
//   [expr.prim.lambda.closure]/7: ONLY a lambda with NO lambda-capture has the conversion
//   function to a function pointer. `[&]{}` HAS a lambda-capture (a capture-default), so
//   `void(*)()` must NOT be constructible from it.
// Expected (gcc/clang): constructible = 0.  ftlc 0.5.5: constructible = 1 (DIFF).
#include <stop_token>
#include <concepts>
#include <cstdio>
int main() {
  int x = 0;
  auto cap = [&]() {};        // capture-default, zero captures -> still NOT convertible to void(*)
  auto nocap = []() {};       // no lambda-capture -> convertible to void(*)
  bool scb_from_cap = std::constructible_from<std::stop_callback<void (*)()>,
                                              const std::stop_token&, decltype(cap)>;
  bool scb_from_nocap = std::constructible_from<std::stop_callback<void (*)()>,
                                                const std::stop_token&, decltype(nocap)>;
  std::printf("scb_from_capture_default=%d scb_from_captureless=%d\n",
              (int)scb_from_cap, (int)scb_from_nocap);
  (void)x;
}
