#include <cstdio>
template<class T> int g(T){ return 1; }
int g(char*){ return 2; }
int main(){ printf("%d\n", g(nullptr)); return 0; }
