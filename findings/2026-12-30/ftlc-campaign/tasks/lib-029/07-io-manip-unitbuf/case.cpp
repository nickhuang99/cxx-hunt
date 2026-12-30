#include <sstream>
#include <iostream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::unitbuf << "a"; auto n1 = os.str().size();
  os << std::nounitbuf << "b";
  std::printf("n1=%zu n2=%zu\n", n1, os.str().size()); }
