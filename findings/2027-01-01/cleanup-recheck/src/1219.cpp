struct A { int f() { return 0; } };
struct B {};
template <class... Ts> struct Both : Ts... { using Ts::f...; };
int main() { Both<A, B> b; return 0; }
