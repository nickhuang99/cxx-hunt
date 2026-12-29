#define A 1
#if 0
#elifdef A
int v = 1;
#endif
int main(){ return v==1?0:1; }
