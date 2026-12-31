#include <thread>
#include <cstdio>
int main(){
  int v = 0;
  std::thread t([&]{ v = 5; });
  t.join();
  std::printf("%d valid=%d\n", v, (int)(std::this_thread::get_id() != std::thread::id()));
}
