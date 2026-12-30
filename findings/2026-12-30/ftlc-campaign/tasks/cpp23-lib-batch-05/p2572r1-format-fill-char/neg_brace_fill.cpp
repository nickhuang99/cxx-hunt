// negative probe: fill char may not be '{' or '}' (brace must be escaped); must be rejected
#include <format>
#include <cstdio>
int main(){
  std::string s = std::format("{:{<5}", 42);
  printf("[%s]\n", s.c_str());
}
