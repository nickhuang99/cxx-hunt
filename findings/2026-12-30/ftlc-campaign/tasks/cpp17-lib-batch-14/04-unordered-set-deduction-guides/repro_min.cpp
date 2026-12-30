#include <unordered_set>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::unordered_set s(std::from_range, v); return (int)s.size(); }
