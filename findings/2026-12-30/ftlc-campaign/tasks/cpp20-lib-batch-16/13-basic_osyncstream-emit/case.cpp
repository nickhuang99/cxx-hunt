#include <syncstream>
#include <iostream>
#include <streambuf>
struct FailBuf : std::streambuf {
  std::streamsize xsputn(const char*, std::streamsize) override { return 0; }
  int overflow(int c) override { return std::char_traits<char>::eof(); }
};
int main(){
  FailBuf fb;
  std::osyncstream os(&fb);
  os << "x";
  os.emit();
  std::cout << "rdstate=" << os.rdstate()
            << " badbit=" << ((os.rdstate() & std::ios_base::badbit) != 0)
            << " failbit=" << ((os.rdstate() & std::ios_base::failbit) != 0) << "\n";
}
