// C++23 guides (5)-(6): map(std::from_range, R) -- since C++23
#include <map>
#include <vector>
#include <utility>
int main(){ std::vector<std::pair<const int,int>> v{{1,2}}; std::map m(std::from_range, v); return (int)m.size(); }
