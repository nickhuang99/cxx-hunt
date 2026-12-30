#include <algorithm>
#include <vector>
#include <ranges>
#include <cstdio>
#define SHOW(t,v,r) do{ std::printf("%s sub=[%d,%d) vals=", t, (int)((r).begin()-(v).begin()), (int)((r).end()-(v).begin())); for(int x:(v)) std::printf("%d,",x); std::printf("\n"); }while(0)
int main(){
  std::printf("-- shift_left --\n");
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_left(v,2); SHOW("L n=2",v,r); std::printf("size=%d\n",(int)r.size()); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_left(v,0); SHOW("L n=0",v,r); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_left(v,5); SHOW("L n=5",v,r); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_left(v,9); SHOW("L n=9",v,r); }
  { std::vector<int> v{1,2,3};      auto r=std::ranges::shift_left(v.begin(),v.end(),1); SHOW("L iter",v,r); }
  std::printf("-- shift_right --\n");
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_right(v,2); SHOW("R n=2",v,r); std::printf("size=%d\n",(int)r.size()); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_right(v,0); SHOW("R n=0",v,r); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_right(v,5); SHOW("R n=5",v,r); }
  { std::vector<int> v{1,2,3,4,5}; auto r=std::ranges::shift_right(v,9); SHOW("R n=9",v,r); }
  { std::vector<int> v{1,2,3};      auto r=std::ranges::shift_right(v.begin(),v.end(),1); SHOW("R iter",v,r); }
  return 0;
}
