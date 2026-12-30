// minimal: duplicate '_' function parameters must be rejected (P2169R4 does not cover parameters)
void f(int _, double _) {}
int main() { return 0; }
