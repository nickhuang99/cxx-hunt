#include <condition_variable>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable cv;
  std::unique_lock<std::mutex> lk(m);
  std::cv_status st = cv.wait_for(lk, std::chrono::milliseconds(1));
  std::cout << (st == std::cv_status::timeout) << " " << (st != std::cv_status::no_timeout) << "\n";
  return st == std::cv_status::timeout ? 0 : 1;
}
