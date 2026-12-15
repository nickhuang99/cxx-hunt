struct S{int a; int b;};
constexpr S s{1,2};
constexpr auto [x,y] = s;
static_assert(x==1 && y==2);
int main(){ return x + y; }
