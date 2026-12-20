// invalid: constexpr fn taking non-literal by value
struct S { ~S(){} };
constexpr int f(S){ return 1; }
int main(){}
