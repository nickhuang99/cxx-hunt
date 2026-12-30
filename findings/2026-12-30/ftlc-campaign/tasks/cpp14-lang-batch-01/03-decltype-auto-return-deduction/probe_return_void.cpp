// Probe (valid in C++14): a bare return deduces void.
auto f() { return; }
int main() { f(); return 0; }
