// NEGATIVE: contextual conversion asks for bool; explicit operator int is not enough.
struct OnlyInt { explicit operator int() const { return 1; } };
int main() { OnlyInt x{}; if (x) return 1; return 0; }   // ill-formed in C++14
