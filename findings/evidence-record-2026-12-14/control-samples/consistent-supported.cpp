constinit int x = 42;   // P1143R2 normal use, GCC>=10 / Clang>=10 officially support
int main(){ return x==42?0:1; }
