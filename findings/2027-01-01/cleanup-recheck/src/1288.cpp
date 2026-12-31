#define A(...) __VA_OPT__(__VA_OPT__(1))
int main() { return A(1); }
