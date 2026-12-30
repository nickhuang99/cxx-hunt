// minimal: incomplete UCN (3 hex digits) must be ill-formed (gcc/clang reject; ftlc 0.5.5 accepts)
const char* s = "\u004";
int main() { return 0; }
