// P2585R1 Improve default container formatting (range-default-formatter for containers)
#include <format>
#include <map>
#include <set>
#include <vector>
#include <cstdio>
int main(){
  std::map<int,int> m{{1,2},{3,4}};
  std::set<int> st{5,6};
  std::vector<char> vc{'a','b'};
  printf("m=[%s]\n", std::format("{}", m).c_str());
  printf("s=[%s]\n", std::format("{}", st).c_str());
  printf("v=[%s]\n", std::format("{}", vc).c_str());
  return 0;
}
