struct A {
    friend bool operator==(const A, const A) = default; // #1 error in Clang
};

struct B {
    friend bool operator==(B, B);
};
bool operator==(const B, const B) = default; // #2 ok

struct C {
    bool operator==(this C, C);
};
bool C::operator==(this const C, const C) = default; // #3 error in Clang
