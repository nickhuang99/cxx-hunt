// min repro: set<int>::emplace("text") must be rejected (const char* is not convertible to int)
#include <set>
#include <cstdio>
int main() { std::set<int> s; s.emplace("text"); std::printf("size=%zu\n", s.size()); return 0; }
