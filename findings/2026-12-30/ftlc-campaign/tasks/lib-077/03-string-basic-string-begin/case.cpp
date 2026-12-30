// DUPLICATE of lib-076/15-string-basic-string-begin (same page 'string/basic string/begin', re-run in this batch)
// string/basic string/begin — std::basic_string::begin / cbegin (C++11 [string.accessors])
#include <string>
#include <cstdio>
#include <iterator>
int main(){
  std::string s="hello";
  std::printf("b=%c dist=%ld cb=%c\n", *s.begin(), (long)std::distance(s.begin(),s.end()), *s.cbegin());
  *s.begin()='H'; std::printf("mod=%s\n", s.c_str());
  std::string e; std::printf("empty=%d\n", (int)(e.begin()==e.end()));
  const std::string cs="abc"; std::printf("const=%c\n", *cs.begin());
  std::printf("range=%s\n", std::string(s.begin()+1,s.end()).c_str());
  return 0;
}
