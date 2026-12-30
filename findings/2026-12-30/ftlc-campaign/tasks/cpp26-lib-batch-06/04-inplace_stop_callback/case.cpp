// [stopcallback.inplace] / P2300R10 (C++26, <stop_token>):
//   template<class CallbackFn> class inplace_stop_callback;
//   registers CallbackFn inline on an inplace_stop_token's stop state.
#include <stop_token>
#include <cstdio>
static int hits = 0;
static void on_stop() { ++hits; }
int main() {
  std::inplace_stop_source src;
  std::inplace_stop_token tok = src.get_token();
  {
    std::inplace_stop_callback<void (*)()> cb(tok, &on_stop);
    src.request_stop();
  }
  std::printf("hits=%d\n", hits);
}
