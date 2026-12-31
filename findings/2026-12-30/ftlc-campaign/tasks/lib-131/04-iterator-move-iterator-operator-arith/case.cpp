#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc","dd"};
  auto mi = std::make_move_iterator(v.begin()); mi++; auto old = mi++; mi--; mi += 1;
  std::printf("val=[%s] old=[%s]\n", std::string(*mi).c_str(), std::string(*old).c_str()); }
