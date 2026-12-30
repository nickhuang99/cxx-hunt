#include <cstdio>

int n = 5;
static int a = n;
static int b = a * 2;

int main() { printf("b = %d (expect 10)\n", b); }
