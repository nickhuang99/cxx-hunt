#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::thread t([&]{ std::this_thread::sleep_for(milliseconds(80)); f.clear(); f.notify_one(); });
  auto t0=steady_clock::now();
  f.wait(true, std::memory_order_acquire);
  auto ms=duration_cast<milliseconds>(steady_clock::now()-t0).count();
  t.join();
  std::printf("blocked=%d test=%d\n", ms>=50?1:0, (int)f.test());
  auto t1=steady_clock::now();
  f.wait(true); // already false -> immediate
  auto ms2=duration_cast<milliseconds>(steady_clock::now()-t1).count();
  std::printf("imm=%d\n", ms2<50?1:0);
  return 0;
}
