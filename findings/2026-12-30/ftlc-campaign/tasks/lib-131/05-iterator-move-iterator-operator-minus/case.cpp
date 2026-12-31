#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto a = std::make_move_iterator(v.begin()); auto b = a + 3;
  std::printf("d=%ld n=%ld\n", (long)(b - a), (long)(a - b)); }
