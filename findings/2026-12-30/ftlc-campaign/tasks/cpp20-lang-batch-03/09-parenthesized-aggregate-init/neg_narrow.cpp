// narrowing in parenthesized aggregate initialization is still ill-formed
struct Point { int x; double y; };
int main() { Point p(1.5, 2); return 0; }
