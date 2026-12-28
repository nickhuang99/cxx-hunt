#include <stdio.h>
#include <time.h>
int main(void){ struct tm t; t.tm_mday = 15; t.tm_mon = 0; t.tm_year=0; char b[64]; strftime(b,64,"%b",&t); printf("strftime %%b = %s\n", b); }
