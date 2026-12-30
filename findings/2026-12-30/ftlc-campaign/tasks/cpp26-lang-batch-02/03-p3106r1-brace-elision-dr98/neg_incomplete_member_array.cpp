struct A { int x, y; };
struct B { int a; A b[]; };
B b = { 1, 2, 3, 4, 5 };
int main() { return sizeof(b.b); }
