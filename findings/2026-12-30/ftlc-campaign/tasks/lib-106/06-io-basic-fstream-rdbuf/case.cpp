#include <fstream>
#include <sstream>
#include <cstdio>
int main(){ std::fstream fs; std::filebuf* p = fs.rdbuf(); std::fstream t; t.rdbuf(p); std::printf("%d\n", (int)(t.rdbuf() == p)); }
