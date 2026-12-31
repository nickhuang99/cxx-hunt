#include <functional>
#include <iostream>
int main() {
  std::function<int(int)> f;
  bool threw = false;
  try { f(1); } catch (const std::bad_function_call&) { threw = true; }
  std::cout << threw << "\n";
  return threw ? 0 : 1;
}
