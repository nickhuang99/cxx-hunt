#include <text_encoding>
#include <cstdio>
int main(){ std::text_encoding e = std::text_encoding::literal(); std::printf("%d\n", (int)e.mib()); }
