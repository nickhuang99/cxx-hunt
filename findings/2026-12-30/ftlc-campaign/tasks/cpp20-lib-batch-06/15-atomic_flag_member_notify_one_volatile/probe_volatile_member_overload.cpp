#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  volatile std::atomic_flag& vf = f;
  std::atomic<int> woken{0};
  std::thread t([&]{ f.wait(true); woken++; });
  std::this_thread::sleep_for(milliseconds(80));
  f.clear();
  vf.notify_one();          // [atomics.flag] has void notify_one() volatile noexcept
  t.join();
  std::printf("woke=%d\n", woken.load());
  return 0;
}
