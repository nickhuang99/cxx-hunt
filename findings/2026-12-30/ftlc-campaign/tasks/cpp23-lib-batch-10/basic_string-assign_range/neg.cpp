#include <string>
#include <vector>
int main(){
  std::string s;
  std::vector<char> v{'a'};
  int* p = nullptr;
  s.assign_range(p);   // int* is not a container-compatible-range<char>
  return 0;
}
