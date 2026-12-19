int main(){ auto f=[](int x) -> decltype([x]{ return x; }()) { return x; }; return f(1); }
