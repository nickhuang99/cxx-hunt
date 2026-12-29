template<class T> const decltype(auto) f(T x) { return (x); }
int main(){ return f(1); }
