// emplace_hint(args...) must construct pair<const int,int>: a single int has no matching ctor
#include <unordered_map>
int main() { std::unordered_map<int, int> m; m.emplace_hint(m.begin(), 1); return 0; }
