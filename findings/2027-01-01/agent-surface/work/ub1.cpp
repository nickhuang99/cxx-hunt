#include <cstdio>
int f(int x){ int a[2] = {1,2}; return a[x]; }
int main(){ std::printf("%d\n", f(3)); return 0; }
