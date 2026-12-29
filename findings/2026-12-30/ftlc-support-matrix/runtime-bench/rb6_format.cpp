#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s; for(int i=0;i<200000;i++) s = std::format("{}:{:.2f}", i, i*0.5); printf("%zu\n", s.size()); }
