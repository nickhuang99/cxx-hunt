#include <thread>
#include <format>
#include <cstdio>
int main(){ std::thread::id id = std::this_thread::get_id();
  std::string s = std::format("{}", id);
  std::printf("%d\n", (int)!s.empty()); }
