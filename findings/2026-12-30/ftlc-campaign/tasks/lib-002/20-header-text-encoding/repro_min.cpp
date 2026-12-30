// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <text_encoding>
#include <cstdio>
int main(){ printf("%d\n", (int)std::text_encoding::literal().mib()); }
