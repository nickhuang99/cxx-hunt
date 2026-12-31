#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; auto h = fb.native_handle(); std::printf("%d\n", (int)(h == nullptr)); }
