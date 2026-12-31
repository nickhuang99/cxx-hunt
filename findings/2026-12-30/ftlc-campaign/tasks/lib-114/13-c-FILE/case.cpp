#include <cstdio>
int main(){ std::FILE* f = std::tmpfile(); if(!f){ std::printf("nofile\n"); return 0; }
  std::fputs("hi", f); std::rewind(f); char buf[8]{};
  size_t n = std::fread(buf, 1, 2, f); std::printf("%zu %d\n", n, std::ferror(f)); std::fclose(f); }
