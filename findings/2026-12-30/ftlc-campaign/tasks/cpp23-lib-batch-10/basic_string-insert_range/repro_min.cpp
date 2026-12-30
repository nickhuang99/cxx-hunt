#include <string>
#include <vector>
int main(){
  std::string s = "a";
  std::vector<char> v{'b'};
  s.insert_range(0, v);   // 0 is not a const_iterator; gcc/clang reject at compile time
  return 0;
}
