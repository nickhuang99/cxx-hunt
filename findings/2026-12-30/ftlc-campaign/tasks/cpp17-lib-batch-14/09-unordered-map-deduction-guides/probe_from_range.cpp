// C++23 P1206R7 from_range guides (9)-(12) for unordered_map (since C++23)
#include <unordered_map>
#include <vector>
#include <string>
int main() { std::vector<std::pair<int, std::string>> v{{1, "a"}}; std::unordered_map m(std::from_range, v); return (int)m.size(); }
