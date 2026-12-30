// negative probe: an ill-formed format string must be rejected at compile time (P2216R3)
#include <format>
#include <cstdio>
int main(){
  std::string s = std::format("{:d}", "str");
  printf("[%s]\n", s.c_str());
}
