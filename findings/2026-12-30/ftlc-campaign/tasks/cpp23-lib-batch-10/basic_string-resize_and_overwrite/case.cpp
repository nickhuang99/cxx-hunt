#include <string>
#include <cstdio>
int main(){
  std::string s = "abc";
  // count > size: buffer has at least count chars; callback writes and returns new size
  s.resize_and_overwrite(10, [](char* p, std::size_t n){
      std::printf("n=%zu ", n);
      p[0]='H'; p[1]='i'; return (std::size_t)2; });
  std::printf("%s|%zu ", s.c_str(), s.size());
  // count smaller than current size: contents truncated first, callback sees count
  s.resize_and_overwrite(1, [](char* p, std::size_t n){ (void)n; p[0]='Z'; return n; });
  std::printf("%s|%zu ", s.c_str(), s.size());
  // callback returns 0
  s.resize_and_overwrite(4, [](char* p, std::size_t n){ (void)p; return n - n; });
  std::printf("%zu|%d\n", s.size(), (int)s.empty());
}
