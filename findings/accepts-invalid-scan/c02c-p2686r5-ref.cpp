// P2686R5 core: constexpr reference to constexpr variable + structured binding in constexpr
struct S{int a; int b;};
constexpr int f(){ constexpr S s{1,2}; auto& [x,y]=s; return x+y; }
static_assert(f()==3);
int main(){}
