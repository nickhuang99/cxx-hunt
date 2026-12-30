// DUPLICATE of lib-076/18-string-basic-string-rend (same page 'string/basic string/rend', re-run in this batch)
// string/basic string/rend — std::basic_string::rend / crend (C++11 [string.accessors])
#include <string>
#include <cstdio>
#include <iterator>
#include <algorithm>
int main(){
  std::string s="xyz";
  std::printf("dist=%ld first=%c crend_eq=%d\n", (long)std::distance(s.rbegin(),s.rend()), *(s.rend()-1), (int)(s.crend()==s.rend()));
  std::reverse(s.begin(),s.end()); std::printf("rev=%s\n", s.c_str());
  std::string e; std::printf("empty=%d\n",(int)(e.rbegin()==e.rend()));
  return 0;
}
