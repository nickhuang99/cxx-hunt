#include <atomic>
#include <cstdio>
int main(){
  int x = 5;
  int y = std::kill_dependency(x);
  std::printf("%d\n", y);
}
