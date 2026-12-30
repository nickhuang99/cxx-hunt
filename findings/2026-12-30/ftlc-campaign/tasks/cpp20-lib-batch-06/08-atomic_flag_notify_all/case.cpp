#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::atomic<int> woken{0};
  std::thread t1([&]{ std::atomic_flag_wait(&f, true); woken++; });
  std::thread t2([&]{ std::atomic_flag_wait(&f, true); woken++; });
  std::this_thread::sleep_for(milliseconds(80));
  f.clear();
  std::atomic_flag_notify_all(&f);
  t1.join(); t2.join();
  std::printf("woke=%d\n", woken.load());
  return 0;
}
