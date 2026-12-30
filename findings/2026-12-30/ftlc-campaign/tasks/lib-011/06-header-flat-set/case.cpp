#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> s{3,1,2,1}; printf("%zu %d\n", s.size(), *s.begin()); }
