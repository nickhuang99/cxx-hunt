#include <ratio>
#include <cstdint>
#include <cstdio>
#include <limits>
int main(){
  std::printf("intmax_size=%d intmax_max=%lld\n", (int)sizeof(std::intmax_t), (long long)std::numeric_limits<std::intmax_t>::max());
  std::printf("yocto_den_ok=%d zepto_den_ok=%d\n",
    (int)(std::yocto::den == 1000000000000000000000000LL),
    (int)(std::zepto::den == 1000000000000000000000LL));
}
