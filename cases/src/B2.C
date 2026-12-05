template<class First, class... Ts> void foo(First, Ts...) {}
template<> void foo(char, int*, double*) {}
int main(){}
