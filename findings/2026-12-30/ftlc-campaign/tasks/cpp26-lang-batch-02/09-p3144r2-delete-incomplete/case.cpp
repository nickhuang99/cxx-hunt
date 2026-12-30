// P3144R2: deleting a pointer to an incomplete type is ill-formed (ISO C++26 [expr.delete]/4)
struct S;
void del(S* p) { delete p; }
int main() { return 0; }
