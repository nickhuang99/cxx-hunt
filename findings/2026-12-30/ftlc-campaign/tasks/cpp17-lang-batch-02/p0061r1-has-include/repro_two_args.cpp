#if __has_include(<cstdio>, "x.h")
int r = 1;
#else
int r = 0;
#endif
int main(){ return r; }
