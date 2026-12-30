#include <unordered_map>
int main() { std::unordered_map<int, int> m{{1, 1}}; return (int)std::erase_if(m, [](const std::pair<const int, int>&) { return true; }); }
