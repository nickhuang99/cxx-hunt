// 07-rvalue-references — NEGATIVE: an rvalue reference cannot bind to an lvalue
// ([dcl.init.ref]/5.2).
int main() {
    int x = 1;
    int&& r = x;
    return r;
}
