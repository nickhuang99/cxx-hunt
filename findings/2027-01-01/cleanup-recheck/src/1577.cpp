int main() { int x = 1; void (*fp)() = [&]{}; (void)fp; (void)x; }
