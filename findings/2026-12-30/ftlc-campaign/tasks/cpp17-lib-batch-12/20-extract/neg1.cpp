// the node handle value() must not be used after the node was re-inserted
// (well-formed expression but UB at run time is not a compile-time negative; instead:
//  extract is not callable with an iterator that belongs to nothing / wrong type)
#include <map>
int main(){ std::map<int,int> m{{1,1}}; std::map<long,int> o{{2,2}}; auto nh = m.extract(o.cbegin()); (void)nh; return 0; }
