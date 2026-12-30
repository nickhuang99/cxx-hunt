// NEGATIVE: a non-const lvalue reference init-capture cannot bind a temporary.
int main() { auto l = [&r = 42] { return r; }; return l(); }
