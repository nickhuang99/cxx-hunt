// utility/pair/swap2 — std::swap(std::pair) (C++11 [pairs.spec])
#include <utility>
#include <string>
#include <cstdio>
int main(){
  std::pair<int,std::string> a(1,"a"), b(2,"b");
  std::swap(a,b);
  std::printf("a=%d,%s b=%d,%s\n", a.first, a.second.c_str(), b.first, b.second.c_str());
  swap(a,b);
  std::printf("back=%d\n", a.first);
  return 0;
}
