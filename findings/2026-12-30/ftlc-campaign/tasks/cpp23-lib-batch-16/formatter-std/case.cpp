#include <queue>
#include <format>
#include <type_traits>
#include <cstdio>
int main(){
  using PQ = std::priority_queue<int>;
  std::printf("formattable=%d dflt=%d\n",
      (int)std::formattable<PQ,char>,
      (int)std::is_default_constructible_v<std::formatter<PQ,char>>);
}
