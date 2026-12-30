// P2165R4 Compatibility between std::tuple and tuple-like objects
#include <tuple>
#include <utility>
#include <cstdio>
int main(){
  std::tuple<int,int> t{std::pair{1,2}};          // ctor from tuple-like
  std::pair<int,int> p{1,3};
  std::tuple<int,int> t2{1,3};
  printf("t=(%d,%d) t==p:%d t<p:%d t2==p:%d\n", std::get<0>(t), std::get<1>(t),
         (int)(t == p), (int)(t < p), (int)(t2 == p));
  t = p;                                           // assignment from tuple-like
  printf("after_assign=%d,%d\n", std::get<0>(t), std::get<1>(t));
  return 0;
}
