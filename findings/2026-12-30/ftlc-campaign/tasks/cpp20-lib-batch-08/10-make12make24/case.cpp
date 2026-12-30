#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int h=0;h<=23;h++) std::printf("m12 %d -> %lld\n", h, (long long)make12(hours{h}).count());
  for (int h=1;h<=12;h++) for (int pm=0;pm<2;pm++) std::printf("m24 %d %d -> %lld\n", h, pm, (long long)make24(hours{h}, pm!=0).count());
  return 0;
}
