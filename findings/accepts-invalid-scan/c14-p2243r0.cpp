// P2243R0 language linkage for templates ; clang official: No
extern "C" { template<class T> void f(T){} }
int main(){}
