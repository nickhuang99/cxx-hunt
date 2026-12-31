#include <cerrno>
#include <cstdio>
int main(){ errno = 0; printf("%d\n", (int)errno); }
