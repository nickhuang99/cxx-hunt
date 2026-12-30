#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os{"pre"}; os << "post";
  std::printf("s=[%s] len=%zu\n", os.str().c_str(), os.str().size()); }
