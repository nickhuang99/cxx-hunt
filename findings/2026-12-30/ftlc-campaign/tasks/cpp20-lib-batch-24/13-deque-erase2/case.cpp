// std::erase / std::erase_if (std::deque) (C++20, [deque.erasure] / P1209R0)
// why: container-aware value/predicate erasure for deque; returns the count.
#include <deque>
#include <cstdio>

int main() {
  std::deque<int> d{1, 2, 1, 3, 1, 4, 4};
  auto n1 = std::erase(d, 1);
  std::printf("erase1=%zu size=%zu:", (size_t)n1, d.size());
  for (int v : d) std::printf(" %d", v); std::printf("\n");

  std::printf("absent=%zu\n", (size_t)std::erase(d, 42));
  auto n2 = std::erase_if(d, [](int v){ return v > 2; });
  std::printf("erase_if_gt2=%zu size=%zu:", (size_t)n2, d.size());
  for (int v : d) std::printf(" %d", v); std::printf("\n");

  // all -> empty, empty -> 0, single element
  auto n3 = std::erase_if(d, [](int){ return true; });
  auto n3b = std::erase(d, 1);
  std::printf("all=%zu empty=%d empty_erase=%zu\n", (size_t)n3, (int)d.empty(), (size_t)n3b);
  std::deque<int> one{7};
  auto n7 = std::erase(one, 7);
  bool one_empty = one.empty();
  std::printf("single=%zu empty=%d\n", (size_t)n7, (int)one_empty);

  // front/back boundaries and order preservation
  std::deque<int> w{9, 1, 2, 9, 3, 9};
  std::erase(w, 9);
  std::printf("order:"); for (int v : w) std::printf(" %d", v); std::printf("\n");
  // erase_if no match
  std::printf("nomatch=%zu\n", (size_t)std::erase_if(w, [](int v){ return v == 99; }));
  return 0;
}
