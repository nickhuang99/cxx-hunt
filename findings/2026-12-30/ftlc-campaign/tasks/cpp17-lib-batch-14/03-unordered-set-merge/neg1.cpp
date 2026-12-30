// merge() with an incompatible source container (different key_type) must not be callable (C++17 [unord.req])
#include <unordered_set>
int main() { std::unordered_set<int> a{1}; std::unordered_set<long> b{2L}; a.merge(b); return (int)a.size(); }
