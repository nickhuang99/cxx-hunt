#include <unordered_map>
#include <vector>
int main() { std::unordered_map<int, int> m; std::vector<std::pair<int, int>> v{{1, 1}, {2, 2}}; m.insert_range(v); return (int)m.size(); }
