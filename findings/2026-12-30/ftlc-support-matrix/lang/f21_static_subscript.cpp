struct S { static int operator[](int x){ return x; } };
int main(){ return S{}[7]==7?0:1; }
