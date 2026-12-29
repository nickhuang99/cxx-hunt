struct NonLit { NonLit():v(42){} ~NonLit(){} int v; };
constexpr int bad(){ NonLit n; return n.v; }
constexpr int x = bad();
int main(){ return x==42?0:1; }
