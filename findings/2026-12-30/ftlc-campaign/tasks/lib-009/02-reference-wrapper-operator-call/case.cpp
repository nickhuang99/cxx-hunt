#include <functional>
#include <cstdio>
int add(int a, int b){ return a + b; }
int main(){ auto r = std::ref(add); printf("%d\n", r(2, 3)); }
