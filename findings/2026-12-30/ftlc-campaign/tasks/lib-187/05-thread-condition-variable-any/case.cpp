#include <condition_variable>
#include <mutex>
#include <chrono>
#include <thread>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable_any cv; bool ready = false;
  std::thread t([&] { std::lock_guard<std::mutex> g(m); ready = true; cv.notify_all(); });
  std::unique_lock<std::mutex> lk(m);
  bool ok = cv.wait_for(lk, std::chrono::seconds(5), [&] { return ready; });
  lk.unlock();
  t.join();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
