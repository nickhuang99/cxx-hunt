// Negative probe: unassigned code point U+0378 is ill-formed in an identifier
int \u0378 = 0;
int main() { return 0; }
