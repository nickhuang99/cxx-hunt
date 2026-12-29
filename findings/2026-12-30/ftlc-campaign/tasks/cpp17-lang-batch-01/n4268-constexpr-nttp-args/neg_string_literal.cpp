template<const char* P> struct S { static char get(){ return P[0]; } };
int main(){ return S<"hi">::get() == 'h' ? 0 : 1; }
