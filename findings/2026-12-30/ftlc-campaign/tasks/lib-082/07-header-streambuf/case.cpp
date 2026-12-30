// header/streambuf — <streambuf>: basic_streambuf::sgetc/sbumpc/sputc/pubseekoff, streambuf adapter (C++11)
#include <streambuf>
#include <sstream>
#include <cstdio>
struct Buf : std::streambuf {
  std::string data;
  Buf(){ data="abc"; char* p=&data[0]; setg(p,p,p+3); }
};
int main(){
  Buf b; std::istream is(&b);
  int c=is.get(); int d=b.sbumpc();
  std::printf("c=%c d=%c\n", c, d);
  std::ostringstream os; std::streambuf* sb=os.rdbuf();
  std::printf("rdbuf=%d\n", sb!=nullptr);
  return 0;
}
