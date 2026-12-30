constexpr int f() { while (true) {} return 1; }
static_assert(f() == 1);
int main() { return 0; }
