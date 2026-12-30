// std::boyer_moore_horspool_searcher (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/boyer_moore_horspool_searcher.html
#include <functional>
#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  std::string pat = "world";
  auto it = std::search(s.begin(), s.end(), std::boyer_moore_horspool_searcher(pat.begin(), pat.end()));
  printf("%ld\n", (long)(it - s.begin())); return 0; }
