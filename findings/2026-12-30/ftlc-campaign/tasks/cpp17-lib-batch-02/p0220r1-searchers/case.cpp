// P0220R1 — Searchers (default_searcher, boyer_moore_searcher, boyer_moore_horspool_searcher)
// ISO: [func.search]; cppreference utility/functional/boyer_moore_searcher.html, boyer_moore_horspool_searcher.html, default_searcher.html
#include <functional>
#include <string>
#include <algorithm>
#include <cctype>
#include <cstdio>
int main(){
  const std::string h = "abcdefgabcdefg";
  const std::string n = "cde";
  auto bm = std::boyer_moore_searcher(n.begin(), n.end());
  auto bmh = std::boyer_moore_horspool_searcher(n.begin(), n.end());
  auto def = std::default_searcher(n.begin(), n.end());
  auto r1 = bm(h.begin(), h.end());
  std::printf("first=%d %d %d\n", (int)(r1.first - h.begin()), (int)(bmh(h.begin(), h.end()).first - h.begin()),
              (int)(def(h.begin(), h.end()).first - h.begin()));
  std::printf("second_end=%d\n", (int)(r1.second - h.begin()));
  // std::search overload taking a searcher
  std::printf("search=%d\n", (int)(std::search(h.begin(), h.end(), bm) - h.begin()));
  // empty needle -> found at first; not found -> {last,last}; needle at start / at end
  const std::string empty, z = "zzz";
  auto bme = std::boyer_moore_searcher(empty.begin(), empty.end());
  auto bmz = std::boyer_moore_searcher(z.begin(), z.end());
  auto rz = bmz(h.begin(), h.end());
  std::printf("empty=%d nf=%d %d\n", (int)(bme(h.begin(), h.end()).first - h.begin()),
              (int)(rz.first == h.end()), (int)(rz.second == h.end()));
  const std::string at_start = "cdexx", at_end = "xxcde";
  std::printf("start=%d end=%d %d\n", (int)(bm(at_start.begin(), at_start.end()).first - at_start.begin()),
              (int)(bm(at_end.begin(), at_end.end()).first - at_end.begin()),
              (int)(bm(at_end.begin(), at_end.end()).second - at_end.begin()));
  // custom predicate
  auto ci = std::boyer_moore_searcher(n.begin(), n.end(),
      [](char a, char b){ return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); });
  const std::string up = "xxCDExx";
  std::printf("ci=%d\n", (int)(ci(up.begin(), up.end()).first - up.begin()));
  // NOTE: pattern_length()/pred() are C++20 (P2632) members in libstdc++ 11; not used here.
  return 0;
}
