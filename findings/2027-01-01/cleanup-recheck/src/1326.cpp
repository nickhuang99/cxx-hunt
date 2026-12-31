struct S { int a, b, c; };
int main() { S s{1,2,3}; auto [a, ...rest] = s; return a + (int)sizeof...(rest); }
