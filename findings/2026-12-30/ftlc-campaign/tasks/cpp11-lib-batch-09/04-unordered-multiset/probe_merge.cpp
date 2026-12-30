// probe: C++17 merge() must NOT exist under -std=c++11 (same version-gate family as extract/try_emplace/contains)
#include <set>
int main() { std::set<int> a{1}, b{2}; a.merge(b); return (int)b.size(); }
