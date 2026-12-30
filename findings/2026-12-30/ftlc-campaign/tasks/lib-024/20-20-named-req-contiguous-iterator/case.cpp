#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){
  printf("%d %d %d %d %d\n", (int)std::contiguous_iterator<std::vector<int>::iterator>,
         (int)std::contiguous_iterator<std::list<int>::iterator>,
         (int)std::contiguous_iterator<int*>,
         (int)std::contiguous_iterator<const int*>,
         (int)std::contiguous_iterator<std::vector<int>::const_iterator>);
}
