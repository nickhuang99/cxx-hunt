// cpp23-lib-batch-18 / std::swap(std::flat_map)  [P0429R9]
#include <flat_map>
#include <utility>
#include <algorithm>
#include <iostream>
#include <cstdio>
int main() {
  std::flat_map<int, char> alice{{1,'a'},{2,'b'},{3,'c'}};
  std::flat_map<int, char> bob{{7,'Z'},{8,'Y'},{9,'X'},{10,'W'}};
  auto print = [](const char* tag, const std::flat_map<int,char>& m) {
    std::printf("%s:", tag);
    for (const auto& n : m) std::printf(" %d:%c", n.first, n.second);
    std::printf("\n");
  };
  print("A0", alice); print("B0", bob);
  std::swap(alice, bob);
  print("A1", alice); print("B1", bob);
  alice.swap(bob);           // member swap back
  print("A2", alice); print("B2", bob);
  std::flat_map<int,char> empty;
  std::swap(empty, alice);
  print("A3", alice); std::printf("E3=%d A3sz=%zu\n", (int)empty.empty(), alice.size());
}
