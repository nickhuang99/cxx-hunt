// 包后有默认实参
template<class... Ts, class Last = int> void foo(Ts..., Last = {}) {}
int main(){ foo(1,2,3); }
