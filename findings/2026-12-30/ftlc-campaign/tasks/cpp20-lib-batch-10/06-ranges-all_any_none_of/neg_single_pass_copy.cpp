#include <algorithm>
#include <sstream>
#include <iterator>
int main(){std::istringstream in("1 2 3"); std::istream_iterator<int> b(in),e;
  return std::ranges::all_of(b,e,[](int x){return x>0;});}
