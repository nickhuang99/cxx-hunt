// C++23 guides (7)-(10): unordered_multiset(std::from_range, R) -- since C++23
#include <unordered_set>
#include <vector>
int main(){ std::vector<int> v{1,2}; std::unordered_multiset s(std::from_range, v); return (int)s.size(); }
