// negative companion: dynamic exception specification is REMOVED in C++17 ([except.spec] / P0003R5).
// `void f() throw(int);` was valid in C++14, ill-formed in C++17.
// Expected: compile error on all three compilers under -std=c++17.
void f() throw(int);

int main() {
    return 0;
}
