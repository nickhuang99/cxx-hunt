// [stoptoken.inplace] / P2300R10 (C++26, <stop_token>):
//   class inplace_stop_token;  models stoppable_token; callbacks stored inline.
#include <stop_token>
#include <cstdio>
int main() {
  std::inplace_stop_token t;
  std::printf("stop_requested=%d stop_possible=%d\n",
              (int)t.stop_requested(), (int)t.stop_possible());
}
