template<class T> struct P { T a; };
int main(){ P p{42}; return p.a - 42; }
