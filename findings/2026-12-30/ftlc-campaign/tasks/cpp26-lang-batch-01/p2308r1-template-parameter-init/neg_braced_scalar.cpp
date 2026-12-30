template<int N> struct A { static constexpr int v = N; };
A<{3}> a;   // P2308R1: list-initialization of a non-type template argument
int main() { return 0; }
