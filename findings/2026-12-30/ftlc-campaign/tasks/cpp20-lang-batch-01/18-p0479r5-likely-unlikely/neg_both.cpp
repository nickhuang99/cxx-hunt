// cannot apply both [[likely]] and [[unlikely]] to the same statement
int main() { int i = 1; [[likely]] [[unlikely]] if (i) return 1; return 0; }
