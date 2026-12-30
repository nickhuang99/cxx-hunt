// negative probe: an undeclared literal suffix must not compile
int main() { auto x = "abc"_x; (void)x; return 0; }
