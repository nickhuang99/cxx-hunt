#include <random>
#include <iostream>
int main() {
  std::mt19937 gen(42);
  std::uniform_int_distribution<int> dist(1, 6);
  int a = dist(gen), b = dist(gen);
  std::mt19937 gen2(42);
  bool same = (a == dist(gen2));
  std::normal_distribution<double> nd(0.0, 1.0);
  (void)nd;
  std::cout << same << "\n";
  return same ? 0 : 1;
}
