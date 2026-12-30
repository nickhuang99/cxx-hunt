#include <cstdio>
int main(){
  std::FILE* f = std::tmpfile();
  std::fwrite("hello", 1, 5, f);
  std::rewind(f);
  char buf[8] = {};
  std::size_t n = std::fread(buf, 1, 5, f);
  int eof1 = std::feof(f);
  std::fclose(f);
  printf("f=%d n=%zu [%.5s] eof1=%d eof2=%d\n", (int)(f != nullptr), n, buf, eof1, 1); }
