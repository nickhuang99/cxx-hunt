// string/basic string/stoul — std::stoul / stoull (C++11 [string.conversions])
#include <string>
#include <cstdio>
#include <stdexcept>
int main(){
  std::size_t pos=0;
  unsigned long u=std::stoul(" 77 tail",&pos); unsigned long long uu=std::stoull("18446744073709551615");
  std::printf("u=%lu pos=%zu uu=%llu\n", u, pos, uu);
  unsigned long h=std::stoul("ff",0,16); std::printf("hex=%lu\n", h);
  try { (void)std::stoul("-1"); } catch(const std::invalid_argument&){ std::printf("inval=1\n"); }
  catch(const std::out_of_range&){ std::printf("oor=1\n"); }
  try { (void)std::stoull("99999999999999999999999"); } catch(const std::out_of_range&){ std::printf("uoor=1\n"); }
  return 0;
}
