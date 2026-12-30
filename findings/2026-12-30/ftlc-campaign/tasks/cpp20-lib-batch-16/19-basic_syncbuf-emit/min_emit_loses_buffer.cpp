#include <syncstream>
#include <iostream>
#include <streambuf>
#include <string>
struct Buf : std::streambuf {
  std::string got; bool fail = true;
  std::streamsize xsputn(const char* s, std::streamsize n) override {
    if (fail) return 0;
    got.append(s, (size_t)n); return n;
  }
  int overflow(int c) override { return c; }
  int sync() override { return 0; }
};
int main(){
  Buf b; std::syncbuf sb(&b);
  sb.sputn("abc",3);
  bool e1 = sb.emit();
  b.fail = false;
  bool e2 = sb.emit();
  std::cout << "e1=" << e1 << " e2=" << e2 << " got=[" << b.got << "]\n";
}
