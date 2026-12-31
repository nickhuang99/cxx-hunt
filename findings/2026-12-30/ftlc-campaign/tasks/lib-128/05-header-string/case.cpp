#include <string>
#include <cstdio>
int main(){ std::string s = "ab"; s += "cd"; std::printf("%zu %s\n", s.size(), s.c_str()); return 0; }
