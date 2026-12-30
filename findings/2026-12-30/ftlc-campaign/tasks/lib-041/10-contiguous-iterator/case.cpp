// C++ named requirement: LegacyContiguousIterator (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/ContiguousIterator.html
#include <iterator>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){ std::vector<int>::iterator it{}; (void)it;
  printf("%d\n", (int)std::is_same_v<std::iterator_traits<std::vector<int>::iterator>::iterator_category, std::random_access_iterator_tag>); return 0; }
