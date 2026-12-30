#include <algorithm>
#include <sstream>
#include <iterator>
int main(){std::istringstream in("1 1"); std::istream_iterator<int> b(in),e;
  auto r=std::ranges::adjacent_find(b,e); return (int)(r==e);}
