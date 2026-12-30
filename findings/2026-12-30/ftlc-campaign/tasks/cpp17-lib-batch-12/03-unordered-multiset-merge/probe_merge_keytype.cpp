// merge from an unordered_map<long,...> source: also ill-formed (different key type)
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1}; std::unordered_map<long,int> b{{2L,2}}; a.merge(b); printf("a=%zu b=%zu\n", a.size(), b.size()); return 0; }
