constexpr int f(){ static constexpr int k = 3; return k; }
static_assert(f()==3);
int main(){}
