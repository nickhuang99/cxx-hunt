int main(){ auto f=[](int x) -> decltype([x]{ return 0; }()) { return x; }; return f(1); }
