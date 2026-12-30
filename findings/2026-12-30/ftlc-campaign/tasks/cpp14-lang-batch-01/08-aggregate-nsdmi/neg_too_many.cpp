// NEGATIVE: more initializers than members.
struct S { int a = 1; int b = 2; };
int main() { S s{1, 2, 3}; return s.a; }
