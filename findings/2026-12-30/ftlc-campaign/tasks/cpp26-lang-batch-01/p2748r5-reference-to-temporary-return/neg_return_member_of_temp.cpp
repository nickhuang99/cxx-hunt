struct S { int x; };
const int& f() { return S{1}.x; }   // returning reference to a subobject of a temporary
int main() { return 0; }
