struct S{int a;};
constexpr S s{1};
constexpr auto [x] = s;
int main(){ auto y = x; return y; }
