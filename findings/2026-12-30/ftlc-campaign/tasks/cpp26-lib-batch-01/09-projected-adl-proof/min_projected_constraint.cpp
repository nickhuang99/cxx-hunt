#include <ranges>
#include <cstdio>
int main(){
  std::projected<int*, int> p{};
  (void)p;
  std::printf("accepted\n");
}
