#include <barrier>
#include <cstdio>
#include <thread>
#include <vector>
int main(){
  int calls = 0, phase = -1;
  auto f = [&]() noexcept { ++calls; };
  std::barrier<decltype(f)> b(3, f);
  phase = 0;
  auto work = [&](int id){ b.arrive_and_wait(); (void)id; b.arrive_and_wait(); };
  std::vector<std::thread> ts;
  for (int i=0;i<3;i++) ts.emplace_back(work, i);
  for (auto& t : ts) t.join();
  std::printf("calls=%d\n", calls);
  std::barrier<> b2(2);
  auto t1 = std::thread([&]{ b2.arrive_and_wait(); });
  auto tok = b2.arrive();
  b2.wait(std::move(tok));
  t1.join();
  std::printf("b2 done=%d\n", 1);
  std::barrier<> b4(2); auto t4 = std::thread([&]{ b4.arrive_and_wait(); }); b4.arrive_and_wait(); t4.join(); std::printf("b4 ok\n");
  std::barrier<> b3(2);
  auto t2 = std::thread([&]{ b3.arrive_and_drop(); });
  b3.arrive_and_drop();
  t2.join();
  std::printf("drop ok\n");
  std::printf("trait=%d\n", (int)(sizeof(std::barrier<decltype(f)>)>0));
}
