template<class F> struct W { F f; };
template<class T> void g(W<T>){}
int main(){ g(W{[](){ return 1; }}); return 0; }
