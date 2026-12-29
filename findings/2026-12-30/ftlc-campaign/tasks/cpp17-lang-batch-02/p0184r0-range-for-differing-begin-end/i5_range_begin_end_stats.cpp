#include <cstdio>
struct R { int a[3]={1,2,3}; int* begin(){ return a; } int* end(){ return a+3; } };
int main(){ int s=0; for (int x : R{}) s+=x; for (int x : R()) s+=x; std::printf("%d\n", s); return 0; }
