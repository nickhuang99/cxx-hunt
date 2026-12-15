// P2752R3 static storage for braced initializers ; clang official: No
struct S{int a,b;};
void f(){ static S s{1,2}; (void)s; }
int main(){ f(); }
