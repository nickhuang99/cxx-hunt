// header/stop token — <stop_token> is C++20 (P0660); under -std=c++11 it must not be usable
#include <stop_token>
#include <cstdio>
int main(){
  std::stop_token t;
  std::printf("stop=%d\n", (int)t.stop_requested());
  return 0;
}
