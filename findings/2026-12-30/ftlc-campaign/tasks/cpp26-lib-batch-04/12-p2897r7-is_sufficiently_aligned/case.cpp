// P2897R7 std::is_sufficiently_aligned — checks a pointer's alignment precondition (C++26)
#include <memory>
#include <cstdio>
int main() {
  alignas(64) char buf[64] = {};
  alignas(8) char b2[8] = {};
  std::printf("%d %d %d %d\n", (int)std::is_sufficiently_aligned<64>((void*)buf),
              (int)std::is_sufficiently_aligned<64>((void*)b2),
              (int)std::is_sufficiently_aligned<8>((void*)b2),
              (int)std::is_sufficiently_aligned<1>((void*)b2));
}
