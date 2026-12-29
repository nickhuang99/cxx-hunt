// P2173R1: attributes on lambdas — front-attr position (between [captures] and (params))
auto a = [] [[nodiscard]] () { return 1; };
auto b = [] [[nodiscard]] (int x) { return x + 2; };
auto c = [] [[deprecated]] () -> int { return 3; };
int main() { return (a() + b(4) + c() == 10) ? 0 : 1; }
