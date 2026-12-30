#include <algorithm>
#include <vector>
#include <iterator>
int main(){std::vector<int> h{1,2}; std::vector<int> o;
  auto r=std::ranges::find_end(h.begin(),h.end(),std::back_inserter(o),std::back_inserter(o));
  return (int)(r.begin()-h.begin());}
