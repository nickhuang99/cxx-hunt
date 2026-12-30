// designators must appear in declaration order ([dcl.init.aggr]) -> ill-formed
struct P { int x; int y; };
int main() { P p{ .y = 1, .x = 2 }; return p.x; }
