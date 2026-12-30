// P1957R2 DR11: Converting from T* to bool should be considered narrowing
// In list-initialization, T* -> bool is narrowing and must be ill-formed.
#include <cstdio>
int main() {
    int x = 0;
    int* p = &x;
    bool b(p);           // direct-init: OK (not a narrowing context)
    bool c = p;          // copy-init: OK
    printf("%d %d\n", b, c);
    // bool d{p};        // must be ill-formed (narrowing) — see neg_pointer_bool.cpp
    // bool e = {p};     // ill-formed
    return 0;
}
