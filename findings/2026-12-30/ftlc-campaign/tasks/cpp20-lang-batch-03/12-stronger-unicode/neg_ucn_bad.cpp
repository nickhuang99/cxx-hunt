// UCN naming a character not allowed in identifiers (U+00A0 NO-BREAK SPACE) is ill-formed
int x\u00A0y = 1;
int main() { return 0; }
