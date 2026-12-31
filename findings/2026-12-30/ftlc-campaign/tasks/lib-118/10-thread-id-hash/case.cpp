#include <thread>
#include <functional>
#include <cstdio>
int main(){ std::thread::id a = std::this_thread::get_id();
  std::hash<std::thread::id> h; std::printf("%d\n", (int)(h(a)==h(a))); }
