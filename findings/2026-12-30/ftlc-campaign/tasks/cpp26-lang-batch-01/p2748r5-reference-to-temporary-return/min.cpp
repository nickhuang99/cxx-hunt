// minimal: returning a reference bound to a temporary must be ill-formed in C++26 (P2748R5)
const int& f() { return 42; }
int main() { return 0; }
