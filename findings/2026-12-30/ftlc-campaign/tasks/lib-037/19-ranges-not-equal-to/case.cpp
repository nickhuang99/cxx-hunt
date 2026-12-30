#include <functional>
#include <cstdio>
int main(){ std::ranges::not_equal_to ne;
  printf("%d %d\n", (int)ne(1, 1), (int)ne(1, 2)); }
