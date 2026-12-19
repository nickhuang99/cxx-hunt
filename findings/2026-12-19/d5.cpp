void f(int x) noexcept(noexcept([x]{ return x; }())) {}
int main(){ f(1); }
