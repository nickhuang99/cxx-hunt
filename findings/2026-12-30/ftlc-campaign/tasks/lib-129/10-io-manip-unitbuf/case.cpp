#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::unitbuf << "x" << std::nounitbuf << "y";
  std::printf("s=%s\n", os.str().c_str()); }
