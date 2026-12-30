#include <algorithm>
#include <vector>
#include <iterator>
int main(){std::vector<int> a{1},b{1}; std::vector<int> o;
  auto r=std::ranges::mismatch(std::back_inserter(o),std::back_inserter(o),b);
  return (int)(r.in1==std::back_inserter(o));}
