// 07-rvalue-references — NEGATIVE: returning a reference to a local rvalue
// ([class.temporary]/4 dangling) is not a compile error in general; instead use
// a real ill-formed rvalue-ref rule: binding a non-const lvalue ref to an rvalue.
int main() {
    int& r = 5;
    return r;
}
