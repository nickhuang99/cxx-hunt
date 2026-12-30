// 01-initializer-lists — NEGATIVE: copy-list-init with an explicit constructor
// [dcl.init.list]/3 + [over.match.list]: explicit ctor cannot be used in copy-list-init.
struct E { explicit E(int); };
int main() {
    E e = {1};
    return 0;
}
