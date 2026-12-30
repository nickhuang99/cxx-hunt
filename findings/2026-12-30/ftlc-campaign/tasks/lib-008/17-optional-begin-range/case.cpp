#include <optional>
#include <cstdio>
int main(){ std::optional<int> a(3), b;
  int n = 0; for (int x : a) n += x; for (int x : b) n += x;
  printf("%d\n", n); }
