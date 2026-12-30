// duplicate designator -> ill-formed
struct P { int x; int y; };
int main() { P p{ .x = 1, .x = 2 }; return p.x; }
