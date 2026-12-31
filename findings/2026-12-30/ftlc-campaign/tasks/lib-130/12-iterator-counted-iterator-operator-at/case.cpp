#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  std::printf("at0=%d at2=%d at3=%d\n", it[0], it[2], it[3]); }
