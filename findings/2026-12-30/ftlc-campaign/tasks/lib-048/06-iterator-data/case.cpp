// std::data (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/data.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; printf("%d\n", *std::data(v)); return 0; }
