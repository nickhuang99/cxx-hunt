#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string a = "abc", b = "abd";
  std::printf("%d %d %d\n", (int)std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end()),
                            (int)std::lexicographical_compare(b.begin(),b.end(),a.begin(),a.end()),
                            (int)std::lexicographical_compare(a.begin(),a.end(),a.begin(),a.end())); }
