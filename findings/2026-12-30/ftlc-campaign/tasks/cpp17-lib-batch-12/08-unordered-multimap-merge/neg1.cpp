#include <unordered_map>
#include <string>
int main(){ std::unordered_multimap<int,std::string> a{{1,"a"}}; std::unordered_multimap<int,int> b{{2,2}}; a.merge(b); return 0; }
