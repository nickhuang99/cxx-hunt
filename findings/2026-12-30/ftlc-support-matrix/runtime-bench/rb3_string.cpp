#include <string>
#include <vector>
#include <cstdio>
int main(){ std::string s; std::vector<std::string> v; for(int i=0;i<200000;i++){ s += std::to_string(i); if(i%4==0){ v.push_back(s.substr(0,32)); } } unsigned long long h=0; for(auto&x:v) h+=x.size(); printf("%llu %zu\n",h,v.size()); }
