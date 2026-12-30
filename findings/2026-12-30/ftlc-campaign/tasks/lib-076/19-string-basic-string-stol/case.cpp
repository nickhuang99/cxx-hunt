// string/basic string/stol — std::stoi / stol / stoll / stod (C++11 [string.conversions])
#include <string>
#include <cstdio>
#include <stdexcept>
int main(){
  std::size_t pos=0;
  int i=std::stoi("  -42abc",&pos); long l=std::stol("2147483648"); long long ll=std::stoll("9000000000");
  std::printf("i=%d pos=%zu l=%ld ll=%lld\n", i, pos, l, ll);
  int b=std::stoi("ff",0,16); std::printf("hex=%d\n", b);
  try { (void)std::stoi("abc"); } catch(const std::invalid_argument&){ std::printf("inval=1\n"); }
  try { (void)std::stoi("99999999999"); } catch(const std::out_of_range&){ std::printf("oor=1\n"); }
  std::size_t p2=0; std::stod("1.5e2g",&p2); std::printf("p2=%zu\n", p2);
  return 0;
}
