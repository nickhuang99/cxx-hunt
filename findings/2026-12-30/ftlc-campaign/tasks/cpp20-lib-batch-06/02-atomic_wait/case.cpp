#include <atomic>
#include <thread>
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  std::atomic<int> a{0};
  std::thread t([&]{ std::this_thread::sleep_for(milliseconds(80)); a.store(1); std::atomic_notify_one(&a); });
  auto t0=steady_clock::now();
  std::atomic_wait(&a, 0);
  auto ms=duration_cast<milliseconds>(steady_clock::now()-t0).count();
  t.join();
  std::printf("blocked=%d val=%d\n", ms>=50?1:0, a.load());
  std::atomic<int> b{7};
  auto t1=steady_clock::now();
  std::atomic_wait_explicit(&b, 3, std::memory_order_relaxed); // value != old -> immediate
  auto ms2=duration_cast<milliseconds>(steady_clock::now()-t1).count();
  std::printf("explicit_imm=%d\n", ms2<50?1:0);
  return 0;
}
