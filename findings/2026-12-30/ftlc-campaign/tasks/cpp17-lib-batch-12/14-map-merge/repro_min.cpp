// merge wrong-key-type overload: map<int,int>::merge(map<long,int>&)
// must NOT be viable ([associative.reqmts] / cppreference: C2 must be a compatible container)
#include <map>
int main(){ std::map<int,int> a{{1,1}}; std::map<long,int> b{{2L,2}}; a.merge(b); return (int)a.size(); }
