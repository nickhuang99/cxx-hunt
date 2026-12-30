// [[likely]] cannot be applied to a declaration statement ([dcl.attr.likelihood])
int main() { [[likely]] int x = 1; return x; }
