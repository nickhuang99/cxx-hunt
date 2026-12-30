#include <syncstream>
#include <sstream>
#include <string>
#include <cstdio>
int main() {
  std::ostringstream os;
  {
    std::osyncstream s(os);
    s << "hello " << 42;
    s.emit();
    s << " then";
  }
  printf("os=[%s]\n", os.str().c_str());
  std::osyncstream bout(os);
  bout << "A";
  bout.emit();
  printf("after_emit=[%s]\n", os.str().c_str());
  return 0;
}
