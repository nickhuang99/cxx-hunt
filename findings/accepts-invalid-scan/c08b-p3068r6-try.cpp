// P3068R6 允许 constexpr 中 throw/catch 被求值
constexpr int f(){ try { throw 1; } catch(int){ return 42; } return 0; }
static_assert(f()==42);
int main(){}
