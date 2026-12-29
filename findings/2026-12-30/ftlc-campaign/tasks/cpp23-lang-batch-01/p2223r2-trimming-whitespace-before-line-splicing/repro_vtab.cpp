// P2223R2 minimal repro: backslash + U+000B (vertical tab) + newline splice.
// [lex.phases] phase 2: backslash followed by zero or more whitespace chars
// other than new-line, then new-line -> all deleted ([lex.pptoken]/2 lists
// U+000B line tabulation as whitespace). The byte after the backslash is a
// real 0x0B VT.
int main() { int a = 12\
34; return a == 1234 ? 0 : 1; }
