#include <vector>
#include <list>
#include <map>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::list<int> l{4,5}; std::map<int,int> m; m[1]=7; m[2]=8;
  printf("%zu %zu %zu %d\n", v.size(), l.size(), m.size(), m[2]); }
