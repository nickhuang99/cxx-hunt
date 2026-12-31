#include <random>
#include <sstream>
#include <cstdio>
int main(){ std::philox_engine a(7); std::ostringstream o; o << a; std::istringstream in(o.str()); std::philox_engine b; in >> b;
  std::printf("%d\n", (int)(a == b)); }
