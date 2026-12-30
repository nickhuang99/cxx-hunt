// [stoptoken] / P2300R10 (C++26, <stop_token>):
//   template<class T, class CallbackFn> using stop_callback_for_t = typename T::template callback_type<CallbackFn>;
#include <stop_token>
#include <cstdio>
static int hits = 0;
static void on_stop() { ++hits; }
int main() {
  std::stop_source s;
  std::stop_token t = s.get_token();
  {
    std::stop_callback_for_t<std::stop_token, void (*)()> cb(t, &on_stop);
    s.request_stop();
  }
  std::printf("hits=%d\n", hits);
}
