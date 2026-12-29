#include <stdio.h>
int main(void){ double s=0; for(long i=1;i<=200000000L;i++) s += 1.0/(double)i; printf("%.10f\n", s); return 0; }
