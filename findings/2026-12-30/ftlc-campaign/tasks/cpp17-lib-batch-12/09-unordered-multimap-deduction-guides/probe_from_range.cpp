// C++23 guides (9)-(12): unordered_multimap(std::from_range, R) -- since C++23
#include <unordered_map>
#include <vector>
#include <utility>
int main(){ std::vector<std::pair<const int,int>> v{{1,2}}; std::unordered_multimap m(std::from_range, v); return (int)m.size(); }
