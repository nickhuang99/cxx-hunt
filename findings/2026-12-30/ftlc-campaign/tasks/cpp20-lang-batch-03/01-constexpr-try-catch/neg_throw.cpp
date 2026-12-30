// P1002R1 still forbids a throw that is NOT caught during constant evaluation.
constexpr int f(int b) {
    try {
        if (b == 0) throw 7;
        return b;
    } catch (...) { return 0; }
}
constexpr int x = f(0);   // caught throw during constant evaluation
static_assert(x == 0);
int main() { return x; }
