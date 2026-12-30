#include <iterator>
#include <vector>
#include <cstdio>
int main(){ using It = std::vector<int>::const_iterator;
  printf("%d\n", (int)std::is_same_v<std::basic_const_iterator<It>, std::basic_const_iterator<It>>); }
