#include <chrono>
#include <format>
#include <cstdio>
#include <string>
int main(){
  using namespace std::chrono;
  std::string a = std::format("{:%A}", weekday{3});
  std::string b = std::format("{:%a %u %w}", weekday{7});
  std::string c = std::format("{:>9%a}", weekday{1});
  std::printf("a=[%s] b=[%s] c=[%s]\n", a.c_str(), b.c_str(), c.c_str());
}
