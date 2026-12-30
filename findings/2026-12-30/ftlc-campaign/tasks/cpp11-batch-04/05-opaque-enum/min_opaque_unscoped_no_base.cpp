// minimal repro (DIFF, C++11): an opaque-enum-declaration of an UNSCOPED enum
// must carry an enum-base ([dcl.enum]/3 C++11). gcc=clang reject, ftlc accepts.
enum E;
int main() { return 0; }
