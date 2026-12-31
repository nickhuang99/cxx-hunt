#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> v{"a","b","c",""};
  std::move_backward(v.begin(), v.begin() + 3, v.end());
  std::printf("%s %s %s %s\n", v[0].c_str(), v[1].c_str(), v[2].c_str(), v[3].c_str());
}
