#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << "ab" << std::endl << "cd";
  std::string s = os.str();
  std::printf("len=%zu nl=%d%s\n", s.size(), (int)(s[2]=='\n'), ""); }
