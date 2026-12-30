#include <stop_token>
#include <cstdio>
#include <thread>
#include <atomic>
#include <functional>
int main(){
  std::stop_source ss;
  std::stop_token st = ss.get_token();
  std::atomic<int> fired{0};
  std::stop_callback<std::function<void()>> c1(st, [&]{ fired++; });
  {
    std::stop_callback<std::function<void()>> c2(st, [&]{ fired++; });
    std::printf("nstop=%d\n", (int)ss.stop_requested());
  }
  bool r1 = ss.request_stop(), r2 = ss.request_stop();
  std::printf("req=%d,%d cb=%d stopped=%d\n", (int)r1, (int)r2, fired.load(), (int)st.stop_requested());
  std::stop_source ss2; std::stop_token t2 = ss2.get_token();
  int late = 0; std::stop_callback<std::function<void()>> c3(t2, [&]{ late++; });
  ss2.request_stop(); std::printf("late=%d\n", late);
  std::stop_token def; std::printf("def=%d poss=%d\n", (int)def.stop_requested(), (int)def.stop_possible());
  std::stop_source moved = std::move(ss); std::printf("moved=%d old=%d\n", (int)moved.stop_requested(), (int)ss.stop_possible());
  std::stop_token cb = st; std::printf("cmp=%d\n", (int)(cb == st));
  std::jthread j([](std::stop_token tk){ while(!tk.stop_requested()) std::this_thread::sleep_for(std::chrono::milliseconds(1)); });
  j.request_stop(); std::printf("jthread_stop=%d\n", (int)j.get_stop_token().stop_requested());
}
