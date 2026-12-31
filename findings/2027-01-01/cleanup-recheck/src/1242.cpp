// repro_alignof_void.cpp
#include <cstdio>
int main(){ printf("%d\n", (int)alignof(void)); return 0; }   // gcc/clang: error; ftlc: cc=0, prints 1

// repro_alignof_incomplete.cpp
struct S;
int main(){ return (int)alignof(S); }                          // gcc/clang: error; ftlc: cc=0
