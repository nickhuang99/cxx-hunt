// Negative probe: U+200D ZERO WIDTH JOINER is excluded from XID_Continue by P1949R7
int a\u200d = 0;              // ill-formed identifier
int main() { return 0; }
