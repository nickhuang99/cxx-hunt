// PR102728: requires statement fails to recognize lambda in unevaluated context
template<class T> requires requires { typename decltype(+[]{})::type; } void f(T){}
int main(){ return 0; }
