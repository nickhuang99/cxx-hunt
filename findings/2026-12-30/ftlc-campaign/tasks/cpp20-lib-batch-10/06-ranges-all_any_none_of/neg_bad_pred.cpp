#include <algorithm>
#include <vector>
#include <string>
int main(){std::vector<int> v{1};
  return std::ranges::all_of(v, [](std::string s){return s.empty();});}
