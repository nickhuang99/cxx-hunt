#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::istringstream e; std::string_view sv = e.view();
  std::istringstream is{"xyz"}; auto p = is.view().data();
  std::printf("esize=%zu has=%d\n", sv.size(), (int)(p != nullptr)); }
