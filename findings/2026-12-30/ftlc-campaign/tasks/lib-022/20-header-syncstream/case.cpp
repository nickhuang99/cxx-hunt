// Standard library header <syncstream> (C++20) — %(P)header/syncstream.html
#include <syncstream>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream oss;
  { std::osyncstream os(oss); os << "abc" << 42 << '\n'; os.emit(); }
  std::string s = oss.str();
  printf("%d %d %s", (int)s.size(), (int)(s == "abc42\n"), s.c_str()); return 0; }
