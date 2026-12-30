#include <condition_variable>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable_any cv; bool ready = false;
  { std::unique_lock<std::mutex> u(m);
    auto st = cv.wait_for(u, std::chrono::milliseconds(1), [&]{ return ready; });
    std::cout << st << "\n";
    return st ? 1 : 0; }
}
