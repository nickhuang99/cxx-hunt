// CTAD for aggregate with designator-ish init
struct A { int x; int y; };
int main(){ A a{.x=1, .y=2}; return a.x; }
