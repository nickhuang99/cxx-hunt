#include <list>
#include <cstdio>
int main(){
  std::list<int> l{1,2,3};
  l.push_front(0);
  l.remove(2);
  std::printf("%zu %d %d\n", l.size(), l.front(), l.back());
  return 0;
}
