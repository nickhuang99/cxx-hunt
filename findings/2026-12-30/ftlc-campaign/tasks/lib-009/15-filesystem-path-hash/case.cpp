#include <filesystem>
#include <cstdio>
int main(){ std::filesystem::path p("x/y");
  std::hash<std::filesystem::path> h;
  printf("%d\n", (int)(h(p) == h(p))); }
