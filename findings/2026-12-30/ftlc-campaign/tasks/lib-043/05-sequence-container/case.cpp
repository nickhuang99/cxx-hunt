// C++ named requirement: SequenceContainer (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SequenceContainer.html
#include <vector>
#include <list>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::list<int> l{4,5};
  printf("%zu %zu %d\n", v.size(), l.size(), v.front()); return 0; }
