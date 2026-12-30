void g(int, int) {}
template<class... T> void f(T... t) { g(t...); }
int main(){ f(1,2,3); return 0; }
