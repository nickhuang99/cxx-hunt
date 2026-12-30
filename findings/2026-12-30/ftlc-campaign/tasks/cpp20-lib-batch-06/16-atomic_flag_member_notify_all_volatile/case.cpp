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
  f.notify_all();
  t1.join(); t2.join();
  std::printf("woke=%d\n", woken.load());
  f.notify_one(); f.notify_all(); // no waiters: no-op
  std::printf("noop_ok=1\n");
  return 0;
}
