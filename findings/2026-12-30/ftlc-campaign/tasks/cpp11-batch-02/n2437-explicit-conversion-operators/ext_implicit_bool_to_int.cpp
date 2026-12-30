struct S { explicit operator bool() const { return true; } };
int main(){ S s; int x = s; return x; }
