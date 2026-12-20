// consteval function using lambda param
consteval int g(int x){ return [](int y){ return y+1; }(x); }
static_assert(g(1)==2);
int main(){}
