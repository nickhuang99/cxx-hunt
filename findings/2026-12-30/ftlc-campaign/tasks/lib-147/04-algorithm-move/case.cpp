#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> a{"x","y"};
  std::vector<std::string> b(2);
  std::move(a.begin(), a.end(), b.begin());
  std::printf("%s %s moved_from_size=%d\n", b[0].c_str(), b[1].c_str(), (int)a[0].size());
}
