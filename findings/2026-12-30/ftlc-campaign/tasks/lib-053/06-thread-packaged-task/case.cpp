#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::packaged_task<int(int)> task([&](int x){ return x * 2; });
  std::future<int> f = task.get_future();
  task(21);
  int v = f.get();
  std::cout << v << "\n";
  return v == 42 ? 0 : 1;
}
