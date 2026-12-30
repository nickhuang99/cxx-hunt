#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{20}};
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)(b>=a));
  printf("%d\n", (a <=> b) < 0); }
