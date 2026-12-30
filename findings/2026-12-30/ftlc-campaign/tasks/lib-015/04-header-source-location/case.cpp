#include <source_location>
#include <cstring>
#include <cstdio>
int main(){
  std::source_location loc = std::source_location::current();
  const char* f = loc.file_name();
  size_t n = std::strlen(f);
  bool ends = n >= 8 && std::strcmp(f + n - 8, "case.cpp") == 0;
  printf("%d %d %d %d\n", (int)loc.line(), (int)ends, (int)(loc.function_name()[0] != 0), (int)(loc.column() > 0));
}
