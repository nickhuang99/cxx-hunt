// consteval lambda in constant expression
consteval int sq(int x) { return x*x; }
static_assert(sq(3)==9);
int main(){}
