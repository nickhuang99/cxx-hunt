#include <iterator>
#include <vector>
#include <cstdio>
int main(){ using It = std::vector<int>::iterator;
  printf("%d\n", (int)std::is_same_v<std::common_type_t<std::basic_const_iterator<It>, It>, std::basic_const_iterator<It>>); }
