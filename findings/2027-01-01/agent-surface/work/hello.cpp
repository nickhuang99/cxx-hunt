#include <cstdio>
#include <string>
int main(int argc, char** argv){ std::string s = argc > 1 ? argv[1] : "world"; std::printf("hello %s\n", s.c_str()); return 0; }
