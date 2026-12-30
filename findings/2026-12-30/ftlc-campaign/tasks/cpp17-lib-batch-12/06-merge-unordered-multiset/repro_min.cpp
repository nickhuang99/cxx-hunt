// merge wrong-key-type overload: unordered_multiset<int>::merge(unordered_multiset<long>&)
// must NOT be viable ([unord.req] / cppreference: C2 must be a compatible container)
#include <unordered_set>
int main(){ std::unordered_multiset<int> a{1}; std::unordered_multiset<long> b{2L}; a.merge(b); return (int)a.size(); }
