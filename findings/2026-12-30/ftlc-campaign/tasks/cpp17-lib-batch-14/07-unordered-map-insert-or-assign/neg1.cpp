// insert_or_assign requires mapped_type assignable from the argument; const int is not ([unord.map.modifiers])
#include <unordered_map>
int main() { std::unordered_map<int, const int> m{{1, 1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
