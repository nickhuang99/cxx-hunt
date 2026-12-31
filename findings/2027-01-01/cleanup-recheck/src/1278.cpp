int n = 0;
struct X { explicit(n) X(int) {} };
int main() { X x(1); (void)x; return 0; }
