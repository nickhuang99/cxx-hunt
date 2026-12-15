// P2686R5: structured binding itself usable as constant expression
struct S{int a; int b;};
constexpr S s{1,2};
constexpr auto [x,y] = s;   // constexpr structured binding declaration
static_assert(x==1);
int main(){}
