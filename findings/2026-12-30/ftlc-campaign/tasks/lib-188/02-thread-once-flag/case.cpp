#include <mutex>
#include <thread>
#include <iostream>
int main() {
  std::once_flag fl;
  int called = 0;
  std::thread a([&] { std::call_once(fl, [&] { ++called; }); });
  a.join();
  std::call_once(fl, [&] { ++called; });
  std::cout << called << "\n";
  return called == 1 ? 0 : 1;
}
