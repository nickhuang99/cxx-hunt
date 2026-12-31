#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::hh_mm_ss h{std::chrono::seconds{3661}};
  std::string s = std::format("{}", h);
  std::printf("%s %lld %lld\n", s.c_str(), (long long)h.hours().count(), (long long)h.minutes().count()); }
