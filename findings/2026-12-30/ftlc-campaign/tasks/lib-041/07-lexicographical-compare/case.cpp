// std::lexicographical_compare (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/lexicographical_compare.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{1,2,4}, c{1,2,3};
  printf("%d %d %d\n", (int)std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end()),
    (int)std::lexicographical_compare(b.begin(),b.end(),a.begin(),a.end()),
    (int)std::lexicographical_compare(a.begin(),a.end(),c.begin(),c.end())); return 0; }
