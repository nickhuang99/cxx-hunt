struct B { B(int); };
struct D : B { D(int); using B::B; };
int main(){ D d(1); }
