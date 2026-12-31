#include <mutex>
#include <thread>
#include <vector>
#include <iostream>
int main() {
  std::once_flag fl;
  int n = 0;
  std::vector<std::thread> v;
  for (int i = 0; i < 4; ++i)
    v.push_back(std::thread([&] { std::call_once(fl, [&] { ++n; }); }));
  for (auto& t : v) t.join();
  std::cout << n << "\n";
  return n == 1 ? 0 : 1;
}
