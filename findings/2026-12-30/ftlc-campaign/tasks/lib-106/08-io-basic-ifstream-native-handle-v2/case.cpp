#include <fstream>
#include <cstdio>
int main(){ std::ifstream fs; auto h = fs.native_handle(); std::printf("%d\n", (int)(h == nullptr)); }
