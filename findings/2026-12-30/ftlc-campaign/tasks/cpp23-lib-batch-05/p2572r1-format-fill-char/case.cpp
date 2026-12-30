// P2572R1: std::format fill character allowances (any Unicode scalar value, incl. multi-byte UTF-8)
#include <format>
#include <cstdio>
#include <string>
int main(){
  printf("[%s]\n", std::format("{:\xE3\x81\x82<5}", 42).c_str());
  printf("[%s]\n", std::format("{:\xF0\x9F\x98\x80>5}", 7).c_str());
  printf("[%s]\n", std::format("{:\xE2\x94\x80^7}", 1).c_str());
  std::string s = std::format("{:>5}", "ab");
  printf("[%s] len=%zu\n", s.c_str(), s.size());
}
