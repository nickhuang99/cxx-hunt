// std::FILE (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/c/FILE.html
#include <cstdio>
int main(){ FILE* f = std::tmpfile(); if (!f) return 1; std::fwrite("hi", 1, 2, f); std::rewind(f);
  char b[4] = {0}; size_t n = std::fread(b, 1, 2, f); std::fclose(f);
  printf("%zu %s\n", n, b); return 0; }
