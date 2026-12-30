#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "hello" << 42; ss.seekg(0);
  std::string_view sv = ss.view();
  std::printf("size=%zu first=%c\n", sv.size(), sv[0]); }
