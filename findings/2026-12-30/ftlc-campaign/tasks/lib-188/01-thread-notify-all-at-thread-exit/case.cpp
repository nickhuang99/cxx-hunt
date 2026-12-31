#include <thread>
#include <mutex>
#include <condition_variable>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable cv; bool ready = false;
  std::thread t([&] {
    std::unique_lock<std::mutex> lk(m);
    ready = true;
    std::notify_all_at_thread_exit(cv, std::move(lk));
  });
  std::unique_lock<std::mutex> lk(m);
  cv.wait(lk, [&] { return ready; });
  lk.unlock();
  t.join();
  std::cout << ready << "\n";
  return ready ? 0 : 1;
}
