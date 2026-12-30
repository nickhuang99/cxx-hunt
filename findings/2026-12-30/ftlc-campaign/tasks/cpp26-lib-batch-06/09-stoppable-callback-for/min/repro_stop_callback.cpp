#include <stop_token>
#include <cstdio>
int main() { std::stop_source s; std::stop_token t = s.get_token(); int k = 0;
  std::stop_callback<void (*)()> cb(t, [&]{});   // [stopcallback]/3: ill-formed — [&]{} has no conversion to void(*)()
  s.request_stop(); std::printf("k=%d\n", k); }
