// taking the address of an immediate function is ill-formed
consteval int sq(int x) { return x * x; }
int main() { auto p = &sq; (void)p; return 0; }
