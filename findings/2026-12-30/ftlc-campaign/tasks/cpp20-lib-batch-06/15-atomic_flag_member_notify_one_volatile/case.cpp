#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::atomic<int> woken{0};
  std::thread t1([&]{ f.wait(true); woken++; });
  std::thread t2([&]{ f.wait(true); woken++; });
  std::this_thread::sleep_for(milliseconds(80));
  f.clear();
  f.notify_one();
  std::this_thread::sleep_for(milliseconds(80));
  int after = woken.load();
  f.notify_all();
  t1.join(); t2.join();
  std::printf("after_one_ge1=%d after_all=%d\n", after>=1?1:0, woken.load());
  return 0;
}
