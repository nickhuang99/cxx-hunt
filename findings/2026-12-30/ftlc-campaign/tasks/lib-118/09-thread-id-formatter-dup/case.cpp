#include <thread>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::thread::id id = std::this_thread::get_id();
  std::string s = std::format("{:>10}", id);
  std::printf("%d\n", (int)(s.size() >= 10)); }
