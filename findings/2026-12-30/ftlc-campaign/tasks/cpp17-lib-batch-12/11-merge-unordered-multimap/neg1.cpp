// merging from a container with an incompatible value_type is ill-formed
#include <unordered_map>
#include <string>
int main(){ std::unordered_multimap<int,std::string> a{{1,"a"}}; std::unordered_multimap<int,double> b{{2,2.0}}; a.merge(b); return 0; }
