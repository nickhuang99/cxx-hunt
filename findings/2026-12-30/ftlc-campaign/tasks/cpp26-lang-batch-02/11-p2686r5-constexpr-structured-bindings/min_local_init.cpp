struct S { int a; int b; };
int f() { S s{1,2}; constexpr auto [x, y] = s; return x + y; }
int main() { return f(); }
