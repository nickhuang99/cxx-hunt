// Minimal repro: ftlc -std=c++17 accepts std::pair<A,B> construction from std::tuple<A,B>.
// C++17 (N4387) has NO tuple->pair constructor; it was added only in C++23 (P2321R2).
// gcc 16.2.0 and clang 23.1.7 (libstdc++ 11 C++17) both reject; ftlc 0.5.5 accepts.
#include <tuple>
#include <utility>
#include <string>
#include <cstdio>
int main() {
  std::tuple<int, std::string> t(1, "a");
  std::pair<int, std::string> p(t);
  std::printf("constructed from tuple: %d/%s\n", p.first, p.second.c_str());
  return 0;
}
