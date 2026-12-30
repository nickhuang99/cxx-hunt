#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}, e;
  printf("%d %d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)(e<a), (int)(e==std::nullopt)); }
