// erase(key) is NOT a member; erase(iterator) returns iterator. extract() of a wrong overload: extract(1,2) must fail.
#include <unordered_set>
int main() { std::unordered_set<int> s{1}; auto n = s.extract(1, 2); (void)n; return 0; }
