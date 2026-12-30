#include <cstdio>
struct S { S(const S&) = delete("do not copy"); };
void take(S) {}
int main() { S a; take(a); return 0; }
