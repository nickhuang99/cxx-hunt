#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  seconds a{10}; minutes b{1};
  std::printf("%d %d %d %d\n", (int)(a<b), (int)(a==b), (int)(a<=b), (int)((a<=>b)<0)); }
