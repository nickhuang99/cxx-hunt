struct S { int a; char b; };
int main(){ return (sizeof(S) >= 5) ? 0 : 1; }
