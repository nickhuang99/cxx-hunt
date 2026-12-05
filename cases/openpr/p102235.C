// PR102235: array not decay to pointer for template function parameter
template<class T> void f(T){}
int main(){ int a[3]; f(a); }
