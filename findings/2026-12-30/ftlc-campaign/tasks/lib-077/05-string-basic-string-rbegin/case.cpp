// DUPLICATE of lib-076/17-string-basic-string-rbegin (same page 'string/basic string/rbegin', re-run in this batch)
// string/basic string/rbegin — std::basic_string::rbegin / crbegin (C++11 [string.accessors])
#include <string>
#include <cstdio>
#include <iterator>
int main(){
  std::string s="abcd";
  std::printf("r=%c dist=%ld cr=%c\n", *s.rbegin(), (long)std::distance(s.rbegin(),s.rend()), *s.crbegin());
  std::string r(s.rbegin(), s.rend()); std::printf("rev=%s\n", r.c_str());
  *s.rbegin()='D'; std::printf("mod=%s\n", s.c_str());
  return 0;
}
