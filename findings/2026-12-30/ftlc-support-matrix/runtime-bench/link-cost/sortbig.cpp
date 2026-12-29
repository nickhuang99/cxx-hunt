#include <vector>
#include <algorithm>
#include <cstdio>
int main(){ std::vector<int> a(5000000); for(int i=0;i<5000000;i++) a[i]=(i*2654435761u)&0xfffffff; std::sort(a.begin(),a.end()); printf("%d\n", a[2500000]); }
