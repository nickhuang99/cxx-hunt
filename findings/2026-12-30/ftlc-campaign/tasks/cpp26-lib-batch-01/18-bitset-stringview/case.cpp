#include <bitset>
#include <string_view>
#include <string>
#include <stdexcept>
#include <cstdio>
int main(){
  std::bitset<8> b{std::string_view("10101010")};
  std::printf("count=%d s=%s\n", (int)b.count(), b.to_string().c_str());
  try { std::bitset<4> bad{std::string_view("10x1")}; std::printf("accepted=%d\n",(int)bad.count()); }
  catch (const std::invalid_argument&) { std::printf("invalid_argument\n"); }
}
