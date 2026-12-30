// C++ named requirement: LegacyRandomAccessIterator (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RandomAccessIterator.html
#include <vector>
#include <iterator>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto it = v.begin();
  printf("%d %d %d\n", it[3], (int)(*(it+2)), (int)(v.end()-it)); return 0; }
