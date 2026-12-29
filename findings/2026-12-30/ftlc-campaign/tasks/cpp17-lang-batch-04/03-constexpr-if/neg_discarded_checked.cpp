// negative companion: outside a template a discarded statement is still fully checked.
// cppreference: "Outside a template, a discarded statement is fully checked."
//   void f() { if constexpr (false) { int i = 0; int *p = i; // Error even though in discarded statement } }
// Expected: compile error on all three compilers.
void f() {
    if constexpr (false) {
        int i = 0;
        int* p = i;  // ill-formed even though discarded
    }
}
int main() {
    f();
    return 0;
}
