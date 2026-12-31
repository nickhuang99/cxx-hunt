#include <generator>
#include <cstdio>
std::generator<int> gen(int n){ for(int i=0;i<n;++i) co_yield i*i; }
int main(){ int s=0; for (int v : gen(4)) s += v; std::printf("%d\n", s); }
