#include <algorithm>
#include <vector>
#include <iterator>
int main(){std::vector<int> h{1},n{1}; std::vector<int> o;
  auto r=std::ranges::search(std::back_inserter(o),std::back_inserter(o),n);
  return 0;}
