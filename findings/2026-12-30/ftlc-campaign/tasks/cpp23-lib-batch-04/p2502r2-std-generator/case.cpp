#include <generator>
#include <vector>
#include <cstdio>
// P2502R2 / P2787R0: std::generator synchronous coroutine generator for ranges
std::generator<int> fib(int n){ int a=0,b=1; for(int i=0;i<n;i++){ co_yield a; int c=a+b; a=b; b=c; } }
std::generator<const int&> refs(std::vector<int>& v){ for (auto& x : v) co_yield x; }
int main(){ for (int x : fib(5)) std::printf("%d ", x); std::vector<int> v{4,5}; for (int x : refs(v)) std::printf("%d", x); std::printf("\n"); }
