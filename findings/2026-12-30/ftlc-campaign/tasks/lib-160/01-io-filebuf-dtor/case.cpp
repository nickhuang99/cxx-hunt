#include <fstream>
#include <cstdio>
int main(){
  FILE* f = std::fopen("fb_tmp.txt", "w"); std::fputs("x", f); std::fclose(f);
  { std::filebuf fb; fb.open("fb_tmp.txt", std::ios::in); std::printf("open=%d\n", (int)fb.is_open()); }
  std::remove("fb_tmp.txt");
  std::printf("done\n");
}
