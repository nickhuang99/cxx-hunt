#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << "a" << std::endl << "b";
  auto s = os.str(); std::printf("size=%zu nl=%d last=%d\n", s.size(), (int)(s[1]=='\n'), (int)(s.back()=='b')); }
