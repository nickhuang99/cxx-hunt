#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{9}; auto da=a.data(); std::swap(a,b);
  std::printf("a=%zu b=%zu moved=%d\n", a.size(), b.size(), (int)(b.data()==da)); }
