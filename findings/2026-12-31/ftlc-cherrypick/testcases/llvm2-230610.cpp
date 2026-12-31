namespace N {
struct B {
    int f(this auto&) { return 1; }  // explicit object member function
    int g() { return 2; }            // implicit object member function
};
}
struct D : private N::B {};

int main() {
    D d;
    return d.N::B::f();  // accepted by Clang; should be ill-formed like d.N::B::g()
}
