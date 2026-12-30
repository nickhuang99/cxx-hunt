#include <unordered_set>
int main() { std::unordered_set<int> s{1, 2}; return (int)std::erase_if(s, [](int x) { return x % 2 == 1; }); }
