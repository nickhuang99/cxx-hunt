#include <numeric>
#include <cstdio>
int main(){ int a[3] = {1,2,3}; printf("%d\n", std::accumulate(a, a+3, 0)); }
