// minimal: surrogate UCN in an ordinary string literal must be ill-formed
char s[] = "\uD800";
int main() { return 0; }
