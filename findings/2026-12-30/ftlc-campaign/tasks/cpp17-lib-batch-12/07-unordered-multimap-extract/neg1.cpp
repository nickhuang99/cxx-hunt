#include <unordered_map>
#include <string>
int main(){ std::unordered_multimap<int,std::string> m{{1,"a"}}; auto nh = m.extract("x"); (void)nh; return 0; }
