#include <string>
#include <vector>
int main(){
  std::string s = "a";
  std::vector<char> v{'b'};
  s.insert_range(0, v);  // position must be an iterator, not size_type
  return 0;
}
