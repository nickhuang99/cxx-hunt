#include <new>
constexpr int f(){ int x = 1; int* p = new(&x) int(2); return *p; }
static_assert(f()==2);
int main(){ return 0; }
