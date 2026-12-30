#include <cstdio>
template<class... T> int n(T... t){ int a[] = { (int)sizeof(t)... }; int s=0; for(unsigned i=0;i<sizeof...(t);++i) s+=a[i]; return s; }
int main(){ printf("%d\n", n(1,2.0,'c')); return 0; }
