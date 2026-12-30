// 06-udl — NEGATIVE: a user-defined literal suffix must start with an underscore
// ([lex.ext]/5: "the ud-suffix shall start with an underscore"; a suffix without
// one is reserved). Also: literal operator with no matching declaration.
long long operator"" foo(long long x) { return x; }
int main() { return (int)1foo; }
