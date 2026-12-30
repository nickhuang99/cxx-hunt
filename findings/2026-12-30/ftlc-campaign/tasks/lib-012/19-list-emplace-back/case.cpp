#include <list>
#include <cstdio>
int main(){ std::list<int> l; l.emplace_back(4); printf("%d\n", l.back()); }
