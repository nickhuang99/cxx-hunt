// NEGATIVE: calling a generic lambda with the wrong number of arguments.
int main() { auto l = [](auto x) { return x; }; return l(); }
