#include <condition_variable>
#include <iostream>
int main() {
  std::condition_variable cv;
  std::condition_variable_any cva;
  (void)cv; (void)cva;
  std::cout << "cv\n";
  return 0;
}
