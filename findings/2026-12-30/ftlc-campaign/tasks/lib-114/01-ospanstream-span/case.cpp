#include <spanstream>
#include <cstdio>
int main(){ char buf[16]{}; std::ospanstream a(buf); a << "hello";
  auto sp = a.span(); std::printf("%zu %d\n", sp.size(), (int)(sp.data()==buf)); }
