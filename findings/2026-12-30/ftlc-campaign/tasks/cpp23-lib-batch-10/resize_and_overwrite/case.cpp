#include <string>
#include <cstdio>
#include <cstring>
int main(){
  std::string s;                    // empty string, growing
  s.resize_and_overwrite(16, [](char* p, std::size_t n){
      std::printf("n=%zu ", n);
      std::memcpy(p, "0123456789", 10); return (std::size_t)10; });
  std::printf("%s|%zu ", s.c_str(), s.size());
  // callback that returns fewer than n after writing
  s.resize_and_overwrite(20, [](char* p, std::size_t n){ (void)n; p[0]='Q'; return (std::size_t)1; });
  std::printf("%s|%zu ", s.c_str(), s.size());
  // count == 0
  s.resize_and_overwrite(0, [](char*, std::size_t n){ return n; });
  std::printf("%zu|%d\n", s.size(), (int)s.empty());
}
