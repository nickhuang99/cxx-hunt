struct B { int b; };
struct D : B { int d = 1; };
class P { int a = 1; public: int b = 2; };
int main() { D d{{2}, 3}; P p{1, 2}; return d.b + d.d + p.b; }
