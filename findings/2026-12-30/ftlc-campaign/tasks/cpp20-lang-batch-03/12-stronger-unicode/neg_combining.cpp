// identifier may not BEGIN with a combining mark (U+0301) - ill-formed by P1041R4
int \u0301bad = 1;
int main() { return bad; }
