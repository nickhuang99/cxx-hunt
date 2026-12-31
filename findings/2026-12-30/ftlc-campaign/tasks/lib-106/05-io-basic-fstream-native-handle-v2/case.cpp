#include <fstream>
#include <cstdio>
int main(){ std::fstream fs; auto h = fs.native_handle(); std::printf("%d\n", (int)(h == nullptr)); }
