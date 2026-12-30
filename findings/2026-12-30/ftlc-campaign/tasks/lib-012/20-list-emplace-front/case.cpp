#include <list>
#include <cstdio>
int main(){ std::list<int> l; l.emplace_front(4); printf("%d\n", l.front()); }
