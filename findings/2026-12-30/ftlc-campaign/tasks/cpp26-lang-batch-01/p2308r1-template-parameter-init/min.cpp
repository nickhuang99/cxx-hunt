// minimal: list-initialized non-type template argument must be accepted (P2308R1)
template<int N> struct A { static constexpr int v = N; };
A<{3}> a;
int main() { return A<{3}>::v - 3; }
