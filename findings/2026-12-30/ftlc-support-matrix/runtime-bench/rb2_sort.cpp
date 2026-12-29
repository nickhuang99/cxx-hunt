#include <vector>
#include <algorithm>
#include <cstdio>
#include <random>
int main(){ std::mt19937 rng(42); std::vector<int> a(2000000); for(auto&x:a) x=rng(); std::sort(a.begin(),a.end()); unsigned long long h=0; for(int i=0;i<(int)a.size();i+=997) h=h*131+a[i]; printf("%llu\n",h); }
