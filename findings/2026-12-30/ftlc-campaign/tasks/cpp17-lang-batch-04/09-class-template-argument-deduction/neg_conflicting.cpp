// negative companion: conflicting deduction from a template constructor is ill-formed.
// cppreference CTAD: template <class T> A(T, T); with A{1, 2.0} -> conflicting deduced types.
// Expected: compile error on all three compilers.
template <class T>
struct Pair2 {
    T a, b;
    Pair2(T x, T y) : a(x), b(y) {}
};

int main() {
    Pair2 p{1, 2.0};  // T deduced as int and double -> error
    return (int)p.a;
}
