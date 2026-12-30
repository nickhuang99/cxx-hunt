#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::istringstream is{"one two three"};
  std::string w; is >> w;
  std::string_view sv = is.view();
  std::printf("w=%s view=[%.*s]\n", w.c_str(), (int)sv.size(), sv.data()); }
