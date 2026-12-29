// Negative probe: a UTF-8 literal that does not fit still rejects
char a[2] = u8"abc";
int main() { return 0; }
