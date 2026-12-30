// 01-initializer-lists — NEGATIVE: narrowing conversion in list-initialization
// [dcl.init.list]/7: a narrowing conversion is ill-formed.
int main() {
    int i{2.5};          // floating -> integer narrowing
    char c{300};         // integer narrowing
    return i + c;
}
