template<class... Ts, class Last> void foo(Ts..., Last) {}
template<> void foo<>(int*, char) {}
int main(){}
