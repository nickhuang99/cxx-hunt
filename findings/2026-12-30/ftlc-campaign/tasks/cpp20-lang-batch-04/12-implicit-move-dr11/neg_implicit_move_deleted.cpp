struct T { T() {} T(const T&) {} T(T&&) = delete; };
T f(T t){ return t; }
int main(){ T t; T u = f(t); (void)u; return 0; }
