// [stopsource.inplace] / P2300R10 (C++26, <stop_token>):
//   class inplace_stop_source; request_stop() returns true only the first time.
#include <stop_token>
#include <cstdio>
int main() {
  std::inplace_stop_source s;
  bool a = s.request_stop();
  bool b = s.request_stop();
  std::printf("first=%d second=%d requested=%d possible=%d\n",
              (int)a, (int)b, (int)s.stop_requested(), (int)s.stop_possible());
}
