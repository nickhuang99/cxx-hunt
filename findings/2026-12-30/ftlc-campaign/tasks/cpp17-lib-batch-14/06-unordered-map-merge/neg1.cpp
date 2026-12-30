// merge() from a container with a different key_type must be ill-formed (C++17 [unord.req] merge)
#include <unordered_map>
int main() { std::unordered_map<int, int> a{{1, 1}}; std::unordered_map<long, int> b{{2L, 2}}; a.merge(b); return (int)a.size(); }
