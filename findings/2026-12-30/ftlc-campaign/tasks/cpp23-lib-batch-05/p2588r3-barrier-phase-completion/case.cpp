// P2588R3: std::barrier phase completion guarantees (completion runs before phase unblocks; arrive_and_drop)
#include <barrier>
#include <thread>
#include <cstdio>
#include <atomic>
int main(){
  std::atomic<int> done{0};
  std::barrier b(2, [&done]() noexcept { done.fetch_add(1); });
  int violations = 0;
  auto worker = [&]{
    for (int i = 1; i <= 4; ++i) {
      b.arrive_and_wait();
      if (done.load() < i) violations++;
    }
  };
  std::thread t1(worker), t2(worker);
  t1.join(); t2.join();
  std::barrier b2(2);
  std::thread t3([&]{ b2.arrive_and_drop(); });
  b2.arrive_and_wait();
  t3.join();
  printf("phases=%d violations=%d\n", done.load(), violations);
}
