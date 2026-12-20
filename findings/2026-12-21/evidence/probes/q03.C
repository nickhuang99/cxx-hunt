// pack capture expansion in lambda (C++20)
template<class... Ts> auto f(Ts... ts){ return [...ts = ts]{ return sizeof...(Ts); }(); }
int main(){ return f(1,2,3); }
