// P0136R1 negative probe: D2 f(1.0) is ill-formed because B1 has no default ctor.
struct B1 { B1(int, int, int) {} };
struct D2 : B1 {
    using B1::B1;
    B1 b;
};
D2 f(1.0);
int main() { return 0; }
