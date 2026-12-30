#include <condition_variable>
#include <mutex>
#include <thread>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable cv; bool ready = false;
  std::thread t([&]{ { std::lock_guard<std::mutex> g(m); ready = true; } cv.notify_one(); });
  { std::unique_lock<std::mutex> u(m); cv.wait(u, [&]{ return ready; }); }
  t.join();
  std::cout << ready << "\n";
  return ready ? 0 : 1;
}
