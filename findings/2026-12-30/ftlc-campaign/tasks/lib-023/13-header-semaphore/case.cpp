#include <semaphore>
#include <cstdio>
#include <thread>
int main(){
  std::counting_semaphore<10> s(2);
  std::printf("max=%ld cur=%ld\n", (long)s.max(), (long)(s.try_acquire() + s.try_acquire() + s.try_acquire()));
  s.release(2);
  bool got = s.try_acquire_for(std::chrono::milliseconds(50));
  std::printf("for=%d\n", (int)got);
  s.release();
  bool got2 = s.try_acquire_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(50));
  std::printf("until=%d\n", (int)got2);
  std::binary_semaphore bs(0);
  std::thread t([&]{ bs.release(); });
  bs.acquire();
  t.join();
  std::printf("bin=%d maxt=%ld\n", (int)bs.try_acquire(), (long)bs.max());
  std::binary_semaphore bs2(1); bs2.acquire(); std::printf("drain=%d\n", (int)bs2.try_acquire());
  static_assert(std::counting_semaphore<3>::max() == 3);
}
