// try_emplace forwards args to the mapped_type ctor; (1,2,3) has no matching pair<const int,int> ctor
#include <unordered_map>
int main() { std::unordered_map<int, int> m; m.try_emplace(1, 2, 3); return 0; }
