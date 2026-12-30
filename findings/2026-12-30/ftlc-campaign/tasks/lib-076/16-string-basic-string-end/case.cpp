// string/basic string/end — std::basic_string::end / cend (C++11 [string.accessors])
#include <string>
#include <cstdio>
#include <iterator>
int main(){
  std::string s="ab";
  auto e=s.end();
  std::printf("dist=%ld last=%c cend_eq=%d\n", (long)std::distance(s.begin(),e), *(e-1), (int)(s.cend()==e));
  s.push_back('c'); std::printf("after_push=%ld\n",(long)std::distance(s.begin(),s.end()));
  const std::string cs="xy"; std::printf("const_end=%d\n",(int)(cs.cend()-cs.cbegin()));
  return 0;
}
