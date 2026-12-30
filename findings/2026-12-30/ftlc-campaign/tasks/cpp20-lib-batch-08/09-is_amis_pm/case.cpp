#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int h=-1;h<=24;h++) std::printf("h%d am=%d pm=%d\n", h, (int)is_am(hours{h}), (int)is_pm(hours{h}));
  return 0;
}
