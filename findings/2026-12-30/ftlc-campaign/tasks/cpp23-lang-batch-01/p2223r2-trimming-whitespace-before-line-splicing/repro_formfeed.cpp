// P2223R2 minimal repro: backslash + U+000C (form feed) + newline splice.
// The byte after the backslash is a real 0x0C FF.
int main() { int a = 12\
34; return a == 1234 ? 0 : 1; }
