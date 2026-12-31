#include <csignal>
#include <iostream>
int main() {
  sig_atomic_t v = 0;
  v = 7;
  std::cout << v << " " << (sizeof(sig_atomic_t) >= 1) << "\n";
  return v == 7 ? 0 : 1;
}
