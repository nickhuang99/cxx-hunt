void bad(int) requires (sizeof(int) == 99) {}
int main() { return 0; }
