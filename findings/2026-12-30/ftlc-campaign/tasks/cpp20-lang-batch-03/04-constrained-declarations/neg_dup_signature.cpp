// two non-template member functions differing only in requires-clause: check whether allowed
struct S {
    void f() requires (sizeof(int) == 4) {}
    void f() requires (sizeof(int) == 8) {}
};
int main() { S s; s.f(); return 0; }
