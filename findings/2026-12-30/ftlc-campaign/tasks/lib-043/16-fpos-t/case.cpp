// std::fpos_t (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/c/fpos_t.html
#include <cstdio>
int main(){ std::fpos_t pos; FILE* f = std::tmpfile(); if (!f) return 1;
  std::fputs("abc", f); int r1 = std::fgetpos(f, &pos); std::fseek(f, 0, SEEK_END); int r2 = std::fsetpos(f, &pos);
  int c = std::fgetc(f); std::fclose(f);
  printf("%d %d %d\n", r1, r2, c); return 0; }
