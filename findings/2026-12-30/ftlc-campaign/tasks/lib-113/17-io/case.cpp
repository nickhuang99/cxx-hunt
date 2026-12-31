#include <iostream>
#include <sstream>
#include <string>
int main(){ std::istringstream in("10 20"); int a,b; in >> a >> b;
  std::ostringstream out; out << a+b; std::printf("%s\n", out.str().c_str()); }
