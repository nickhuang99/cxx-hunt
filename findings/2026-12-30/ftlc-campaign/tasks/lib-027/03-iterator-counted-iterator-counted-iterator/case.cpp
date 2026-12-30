#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3};
  std::counted_iterator<int*> d; std::counted_iterator<int*> it{a+1, 2};
  std::counted_iterator<const int*> cit{it};
  std::printf("d=%ld it=%ld v=%d cit=%ld cv=%d\n", (long)d.count(), (long)it.count(), *it, (long)cit.count(), *cit); }
