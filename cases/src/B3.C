template<class First, class Extra, class... Ts> void foo(First, Extra, Ts...) {}
template<> void foo(char, double, int*, double*) {}
int main(){}
