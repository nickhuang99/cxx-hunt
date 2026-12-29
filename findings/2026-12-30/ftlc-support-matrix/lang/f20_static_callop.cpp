struct S { static int operator()(int x){ return x*2; } };
int main(){ return S{}(21)==42?0:1; }
