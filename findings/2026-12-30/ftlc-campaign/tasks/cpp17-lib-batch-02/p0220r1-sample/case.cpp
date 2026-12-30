// P0220R1 — std::sample
// ISO: [alg.random.sample]; cppreference algorithm/sample.html
#include <algorithm>
#include <random>
#include <vector>
#include <list>
#include <iterator>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  std::mt19937 g(42);
  std::vector<int> o;
  std::sample(v.begin(), v.end(), std::back_inserter(o), 3, g);
  int sum = 0; for (int x : o) sum += x;
  std::printf("n=%d inrange=%d sum_ok=%d\n", (int)o.size(),
              (int)std::all_of(o.begin(), o.end(), [](int x){ return x >= 1 && x <= 7; }),
              (int)(sum > 3 && sum < 21));
  std::vector<int> z;
  std::sample(v.begin(), v.end(), std::back_inserter(z), 0, g);
  std::printf("n0=%d\n", (int)z.size());
  std::vector<int> big;
  std::sample(v.begin(), v.end(), std::back_inserter(big), 100, g);
  std::sort(big.begin(), big.end());
  std::printf("nbig=%d eq=%d\n", (int)big.size(), (int)(big == v));
  std::list<int> lst(v.begin(), v.end());
  std::vector<int> ol;
  std::sample(lst.begin(), lst.end(), std::back_inserter(ol), 2, g);
  std::printf("list_n=%d\n", (int)ol.size());
  std::vector<int> e, oe;
  std::sample(e.begin(), e.end(), std::back_inserter(oe), 2, g);
  std::printf("empty=%d\n", (int)oe.size());
  std::mt19937 g1(7), g2(7);
  std::vector<int> a1, a2;
  std::sample(v.begin(), v.end(), std::back_inserter(a1), 4, g1);
  std::sample(v.begin(), v.end(), std::back_inserter(a2), 4, g2);
  std::printf("repro=%d\n", (int)(a1 == a2));
  return 0;
}
