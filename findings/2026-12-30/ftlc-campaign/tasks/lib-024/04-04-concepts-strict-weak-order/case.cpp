#include <concepts>
#include <cstdio>
struct Lt { bool operator()(int a, int b) const { return a < b; } };
struct Un { bool operator()(int a) const { return a < 0; } };
int main(){
  printf("%d %d\n", (int)std::strict_weak_order<Lt, int, int>, (int)std::strict_weak_order<Un, int, int>);
}
