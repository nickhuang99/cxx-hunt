int main(){ auto f = [](int x) -> decltype(x) { return x; }; return f(1)==1?0:1; }
