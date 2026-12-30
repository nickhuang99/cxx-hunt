// std::data is C++17 ([iterator.range] / N4288) — not available in -std=c++14
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; printf("%d\n", *std::data(v)); return 0; }
