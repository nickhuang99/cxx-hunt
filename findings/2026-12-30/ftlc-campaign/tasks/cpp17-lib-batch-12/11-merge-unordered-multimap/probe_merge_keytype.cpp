// merge source with a DIFFERENT key type: no matching merge overload ([unord.req] merge
// requires the same key_type/value_type). gcc/clang reject; ftlc's unconstrained merge accepts.
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_multimap<int,std::string> a{{1,"a"}}; std::unordered_multimap<long,std::string> b{{2L,"b"}}; a.merge(b); printf("a=%zu b=%zu\n", a.size(), b.size()); return 0; }
