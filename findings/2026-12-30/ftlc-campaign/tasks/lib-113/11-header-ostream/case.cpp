#include <ostream>
#include <sstream>
#include <string>
int main(){ std::ostringstream o; o << "x=" << 42 << ' ' << 1.5; std::string s = o.str(); std::printf("%s\n", s.c_str()); }
