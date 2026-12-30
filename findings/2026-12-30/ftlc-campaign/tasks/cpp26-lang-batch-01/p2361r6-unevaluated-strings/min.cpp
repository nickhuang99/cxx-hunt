// minimal: encoding-prefixed unevaluated string must be ill-formed (P2361R6 [lex.string.uneval]/1)
static_assert(true, L"w");
int main() { return 0; }
