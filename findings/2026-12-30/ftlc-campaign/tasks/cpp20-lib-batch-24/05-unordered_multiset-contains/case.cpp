// std::unordered_multiset::contains (C++20, [unord.req] / P0458R2)
// why: membership query returning bool, available on the unordered associative
//      containers in C++20; equivalent-key multiplicity does not change the bool.
#include <unordered_set>
#include <cstdio>
#include <string>

int main() {
  std::unordered_multiset<int> ms{1, 1, 2, 3, 3, 3};
  std::printf("has1=%d has2=%d has9=%d size=%zu count3=%zu\n",
              ms.contains(1), ms.contains(2), ms.contains(9), ms.size(), ms.count(3));
  // erase one of three 3s -> still contained; erase all -> gone
  ms.erase(ms.find(3));
  std::printf("after_one_erase3 has3=%d count3=%zu\n", ms.contains(3), ms.count(3));
  ms.erase(3);
  std::printf("after_all_erase3 has3=%d\n", ms.contains(3));

  // empty container, and after clear()
  std::unordered_multiset<int> e;
  std::printf("empty=%d\n", e.contains(1));
  e.insert(5); e.insert(5);
  std::printf("inserted has5=%d count5=%zu\n", e.contains(5), e.count(5));
  e.clear();
  std::printf("cleared=%d\n", e.contains(5));

  // string keys (std::hash<std::string>)
  std::unordered_multiset<std::string> ss{"aa", "aa", "bb"};
  std::printf("str aa=%d bb=%d cc=%d\n", ss.contains("aa"), ss.contains("bb"), ss.contains("cc"));
  // rehash preserves membership
  ss.rehash(64);
  std::printf("rehash aa=%d\n", ss.contains("aa"));
  return 0;
}
