#include <memory>
#include <cstdio>
int main() { auto a = std::make_shared<int[4]>(); printf("v=%d,%d,%d,%d\n", a[0], a[1], a[2], a[3]); return 0; }
