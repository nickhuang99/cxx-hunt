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
  a.notify_all();
  t1.join(); t2.join();
  std::printf("woke=%d\n", woken.load());
  a.notify_one(); a.notify_all();
  std::printf("noop_ok=1\n");
  return 0;
}
