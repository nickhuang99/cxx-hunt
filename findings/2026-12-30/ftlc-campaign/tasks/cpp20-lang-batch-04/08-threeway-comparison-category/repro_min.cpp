struct A { int v; bool operator<(const A& o) const { return v < o.v; } };
int main(){ A a{2}, b{1}; return a > b; }
