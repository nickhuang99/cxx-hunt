struct S { int a; int b; };
int main(){ auto [a, b] = S{1,2}; return (a==1 && b==2)?0:1; }
