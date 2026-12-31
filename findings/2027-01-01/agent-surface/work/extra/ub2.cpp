#include <cstdio>
int f(int x){ int a[4] = {1,2,3,4}; return a[x]; }
int main(int argc, char**){ std::printf("%d\n", f(3)); return 0; }
