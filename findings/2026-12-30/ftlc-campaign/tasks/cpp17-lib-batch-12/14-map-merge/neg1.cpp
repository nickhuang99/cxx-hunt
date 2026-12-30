#include <map>
int main(){ std::map<int,int> a{{1,1}}; std::map<long,int> b{{2,2}}; a.merge(b); return 0; }
