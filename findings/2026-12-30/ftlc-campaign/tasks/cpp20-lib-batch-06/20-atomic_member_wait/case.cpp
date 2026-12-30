#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic<int> a{0};
  std::thread t([&]{ std::this_thread::sleep_for(milliseconds(80)); a.store(7); a.notify_one(); });
  auto t0=steady_clock::now();
  a.wait(0, std::memory_order_acquire);
  auto ms=duration_cast<milliseconds>(steady_clock::now()-t0).count();
  t.join();
  std::printf("blocked=%d val=%d\n", ms>=50?1:0, a.load());
  auto t1=steady_clock::now();
  a.wait(3); // value already != old -> immediate
  auto ms2=duration_cast<milliseconds>(steady_clock::now()-t1).count();
  std::printf("imm=%d\n", ms2<50?1:0);
  const std::atomic<int>& ca = a;
  ca.wait(3, std::memory_order_relaxed); // const overload
  std::printf("const_ok=1\n");
  return 0;
}
