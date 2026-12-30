char s[] = "\uD800";   // surrogate code point is not encodable (ill-formed since P1854R4)
int main() { return 0; }
