// minimal repro: the long double form std::assoc_laguerrel is missing in ftlc
#include <cmath>
#include <cstdio>
int main(){ printf("%.4Lf\n", std::assoc_laguerrel(1, 1, 0.5L)); return 0; }
