A() = default;          // OK
A(int v) : v(v) { }     // OK
const int& v = 42;      // OK