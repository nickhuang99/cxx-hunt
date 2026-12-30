// negative probe: width larger than field is fine but invalid spec (bad type for string) must fail
#include <format>
#include <cstdio>
int main(){
  std::string s = std::format("{:5x}", "ab");
  printf("[%s]\n", s.c_str());
}
