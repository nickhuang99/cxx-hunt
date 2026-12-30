#include <algorithm>
#include <forward_list>
int main(){std::forward_list<int> l{1,2};
  auto r=std::ranges::move_backward(l.begin(),l.end(),l.end());
  return 0;}
