template<class T> const decltype(auto) f(T) { return T{}; }
int main(){ return f(1); }
