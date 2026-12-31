#include <fstream>
#include <cstdio>
int main(){ std::ifstream fs; std::filebuf* p = fs.rdbuf(); std::printf("%d\n", (int)(p != nullptr)); }
