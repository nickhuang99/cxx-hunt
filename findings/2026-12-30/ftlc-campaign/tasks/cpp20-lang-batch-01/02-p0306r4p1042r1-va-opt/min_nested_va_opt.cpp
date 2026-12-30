// minimal repro: __VA_OPT__ nested in its own replacement tokens — ill-formed per [cpp.replace]
#define A(...) __VA_OPT__(__VA_OPT__(1))
int main() { return A(1); }
