#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::thread t([&]{ std::this_thread::sleep_for(milliseconds(80)); f.clear(); std::atomic_flag_notify_one(&f); });
  auto t0=steady_clock::now();
  std::atomic_flag_wait_explicit(&f, true, std::memory_order_acquire);
  auto ms=duration_cast<milliseconds>(steady_clock::now()-t0).count();
  t.join();
  std::printf("blocked=%d val=%d\n", ms>=50?1:0, (int)std::atomic_flag_test(&f));
  std::atomic_flag_wait_explicit(&f, true, std::memory_order_acquire); // already false -> immediate
  std::printf("imm=1\n");
  return 0;
}
