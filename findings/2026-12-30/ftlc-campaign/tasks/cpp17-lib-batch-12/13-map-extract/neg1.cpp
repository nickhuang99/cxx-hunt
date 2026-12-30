#include <map>
int main(){ std::map<int,int> m{{1,1}}; auto nh = m.extract("x"); (void)nh; return 0; }
