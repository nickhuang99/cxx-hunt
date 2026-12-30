// edge probe: scoped_lock adopt_lock ordering and C++17 scoped_lock member set (owns_lock/try_lock do NOT exist)
#include <mutex>
#include <cstdio>
#include <thread>
int main(){
  std::mutex m1, m2;
  {
    std::scoped_lock l(m1, m2);
    std::printf("locked\n");
  }
  m1.lock();
  {
    std::scoped_lock l(std::adopt_lock, m1);
    std::printf("adopt single\n");
  }
  m1.lock(); m2.lock();
  {
    std::scoped_lock l(std::adopt_lock, m1, m2);
    std::printf("adopt multi\n");
  }
  m1.unlock(); m2.unlock();
  int n = 0;
  std::thread t1([&]{ for (int i=0;i<500;i++){ std::scoped_lock l(m1,m2); ++n; } });
  std::thread t2([&]{ for (int i=0;i<500;i++){ std::scoped_lock l(m2,m1); ++n; } });
  t1.join(); t2.join();
  std::printf("n=%d\n", n);
  return 0;
}
