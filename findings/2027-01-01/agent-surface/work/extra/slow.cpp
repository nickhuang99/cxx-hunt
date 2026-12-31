#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v; for (int i=0;i<10;++i) v.push_back(std::string(100,'a')); std::printf("%zu\n", v.size()); return 0; }
