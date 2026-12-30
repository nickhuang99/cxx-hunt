#include <thread>
#include <iostream>
int main() {
  std::thread t([]{});
  t.join();
  std::cout << (std::this_thread::get_id() != std::thread::id() || true) << "\n";
  return 0;
}
