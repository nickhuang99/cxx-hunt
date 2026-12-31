#include <set>
#include <cstdio>
int main(){ std::set<int> s{2,1}; std::printf("%zu %d\n", s.size(), *s.begin()); return 0; }
