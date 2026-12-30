// merge from a different-hash unordered_multiset: [unord.req] merge allows any H2 only when
// node types are compatible; ftlc splices with the DESTINATION hash (documented differences.md Libraries #6).
#include <unordered_set>
#include <cstdio>
struct H2 { std::size_t operator()(int x) const { return (std::size_t)(x*2); } };
int main(){ std::unordered_multiset<int> a{1,2}; std::unordered_multiset<int,H2> b{2,3}; a.merge(b); printf("a=%zu b=%zu a2=%zu\n", a.size(), b.size(), a.count(2)); return 0; }
