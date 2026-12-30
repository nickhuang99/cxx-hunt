// P2675R1: improving std::format width estimation (display width of CJK / emoji / combining marks)
#include <format>
#include <cstdio>
#include <string>
int main(){
  printf("[%s]\n", std::format("{:>5}", "ab").c_str());
  printf("[%s]\n", std::format("{:>5}", "日本").c_str());
  printf("[%s]\n", std::format("{:>6}", "日本語").c_str());
  printf("[%s]\n", std::format("{:>5}", "\xF0\x9F\x98\x80").c_str());
  printf("[%s]\n", std::format("{:>4}", "a\xCC\x81").c_str());
  std::string r = std::format("{:>100}", "ab");
  printf("len=%zu\n", r.size());
}
