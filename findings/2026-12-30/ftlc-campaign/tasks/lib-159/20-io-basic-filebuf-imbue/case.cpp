#include <fstream>
#include <cstdio>
struct MyBuf : std::filebuf { using std::filebuf::imbue; };
int main(){
  MyBuf fb;
  fb.imbue(std::locale());
  std::filebuf* r = fb.open("/dev/null", std::ios::in);
  int op = (int)(r != nullptr);
  int io = (int)fb.is_open();
  std::printf("open_after=%d is_open=%d\n", op, io);
}
