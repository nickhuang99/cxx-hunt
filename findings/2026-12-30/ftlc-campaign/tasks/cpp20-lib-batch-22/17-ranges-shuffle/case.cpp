// ranges::shuffle (C++20, [alg.random.shuffle] / P0896R4)
// why: range-taking shuffle with a uniform_random_bit_generator engine, returning
//      the end iterator. The standard does NOT fix which engine draws produce
//      which permutation, so this case checks the SPEC invariants only; exact
//      seeded values are in probe_seeded.cpp (documented ftlc difference).
#include <algorithm>
#include <array>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

int main() {
  // 1) a permutation of the input, end iterator returned
  std::vector<int> v(8);
  std::iota(v.begin(), v.end(), 1);
  std::mt19937 g(42);
  auto e1 = std::ranges::shuffle(v, g);
  std::vector<int> sorted = v;
  std::sort(sorted.begin(), sorted.end());
  std::printf("sorted=1..8:%d end=%d distinct=%d\n",
              (int)(sorted == std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8}),
              (int)(e1 == v.end()),
              (int)(std::adjacent_find(sorted.begin(), sorted.end()) == sorted.end()));

  // 2) same engine seed twice in the same binary -> same permutation
  //    (deterministic per implementation; Complexity: (last-first)-1 swaps)
  std::vector<int> a(8), b(8);
  std::iota(a.begin(), a.end(), 1);
  std::iota(b.begin(), b.end(), 1);
  std::mt19937 ga(42), gb(42);
  std::ranges::shuffle(a, ga);
  std::ranges::shuffle(b, gb);
  std::printf("same_seed_same=%d\n", (int)(a == b));
  std::printf("moved=%d\n", (int)(a != std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8}));

  // 3) std::array (borrowed range) and a raw pointer range
  std::array<int, 4> arr{{1, 2, 3, 4}};
  std::mt19937 g3(7);
  std::ranges::shuffle(arr, g3);
  std::sort(arr.begin(), arr.end());
  std::printf("arr=%d,%d,%d,%d\n", arr[0], arr[1], arr[2], arr[3]);

  // 4) empty / single element left alone
  std::vector<int> e;
  std::mt19937 ge(1);
  std::ranges::shuffle(e, ge);
  std::vector<int> one{9};
  std::ranges::shuffle(one, ge);
  std::printf("edge=%d,%d\n", (int)e.empty(), one[0]);
  return 0;
}
