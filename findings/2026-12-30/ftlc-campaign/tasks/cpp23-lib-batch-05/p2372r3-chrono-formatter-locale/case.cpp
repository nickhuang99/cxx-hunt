// P2372R3: chrono formatters are locale-independent by default; L opts into localized formatting
#include <format>
#include <chrono>
#include <cstdio>
int main(){
  auto d = std::chrono::duration<double>(4.25);
  printf("S=[%s] L=[%s]\n", std::format("{:%S}", d).c_str(), std::format("{:L%S}", d).c_str());
  auto s = std::chrono::seconds(125);
  printf("M=[%s] L2=[%s]\n", std::format("{:%M:%S}", s).c_str(), std::format("{:L%M:%S}", s).c_str());
  std::chrono::hh_mm_ss hms(d);
  printf("H=[%s] L3=[%s]\n", std::format("{:%S}", hms).c_str(), std::format("{:L%S}", hms).c_str());
}
