// min repro: C++20 contains() must not exist under -std=c++11
#include <unordered_set>
int main() { std::unordered_set<int> s{1}; return s.contains(1) ? 0 : 1; }
