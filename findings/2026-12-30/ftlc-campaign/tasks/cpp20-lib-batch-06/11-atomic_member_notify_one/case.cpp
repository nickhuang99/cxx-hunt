#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic<int> a{0};
  std::atomic<int> woken{0};
  std::thread t1([&]{ a.wait(0); woken++; });
  std::thread t2([&]{ a.wait(0); woken++; });
  std::this_thread::sleep_for(milliseconds(80));
  a.store(1);
  a.notify_one();
  std::this_thread::sleep_for(milliseconds(80));
  int after = woken.load();
  a.notify_all();
  t1.join(); t2.join();
  std::printf("after_one_ge1=%d after_all=%d\n", after>=1?1:0, woken.load());
  return 0;
}
