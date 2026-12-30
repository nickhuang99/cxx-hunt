// P0156R2 std::scoped_lock
#include <mutex>
#include <cstdio>
#include <thread>
int main(){
  std::mutex m1, m2;
  int counter = 0;
  std::thread t1([&]{ for (int i=0;i<1000;i++){ std::scoped_lock l(m1,m2); ++counter; } });
  std::thread t2([&]{ for (int i=0;i<1000;i++){ std::scoped_lock l(m2,m1); ++counter; } });
  t1.join(); t2.join();
  std::printf("counter=%d\n", counter);
  // single mutex + adopt_lock
  m1.lock();
  { std::scoped_lock l(std::adopt_lock, m1); std::printf("adopt ok\n"); }
  // CTAD with one mutex
  { std::scoped_lock l(m1); std::printf("ctad ok\n"); }
  m1.lock(); m1.unlock();
  std::printf("done\n");
  return 0;
}
