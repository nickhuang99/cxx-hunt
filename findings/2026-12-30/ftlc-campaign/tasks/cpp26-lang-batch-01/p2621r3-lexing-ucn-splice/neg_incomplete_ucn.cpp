const char* s = "\u00\u0041";   // '\u00' is not a valid UCN (needs 4 hex digits)
int main() { return 0; }
