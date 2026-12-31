#include <ostream>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << 42; std::printf("%s\n", o.str().c_str()); }
