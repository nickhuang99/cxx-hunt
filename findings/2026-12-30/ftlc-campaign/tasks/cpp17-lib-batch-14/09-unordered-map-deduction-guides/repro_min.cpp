#include <unordered_map>
#include <vector>
#include <string>
int main() { std::vector<std::pair<int, std::string>> v{{1, "a"}}; std::unordered_map m(std::from_range, v); return (int)m.size(); }
