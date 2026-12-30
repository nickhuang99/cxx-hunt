// NEGATIVE in C++14: a class with a base class is NOT an aggregate until C++17.
struct B { int b; };
struct D : B { int d = 1; };
int main() { D d{{2}, 3}; return d.b + d.d; }
