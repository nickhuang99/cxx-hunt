struct B { int b; };
struct D : B { int d = 1; };
int main() { D d{{2}, 3}; return d.b + d.d; }
