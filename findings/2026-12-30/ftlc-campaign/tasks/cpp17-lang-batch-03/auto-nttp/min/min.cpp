template<auto N> struct C { static constexpr auto v = N; };
int main(){ return (int)C<1.5>::v; }
