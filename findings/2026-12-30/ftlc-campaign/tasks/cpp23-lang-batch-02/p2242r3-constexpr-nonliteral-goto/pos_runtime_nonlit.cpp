struct NonLit { NonLit():v(42){} ~NonLit(){} int v; };
constexpr int bad(){ NonLit n; return n.v; }
int main(){ return bad()==42?0:1; }
