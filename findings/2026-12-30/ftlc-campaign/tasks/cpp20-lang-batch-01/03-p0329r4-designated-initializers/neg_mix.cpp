// cannot mix designated and non-designated initializers -> ill-formed
struct P { int x; int y; };
int main() { P p{ .x = 1, 2 }; return p.x; }
