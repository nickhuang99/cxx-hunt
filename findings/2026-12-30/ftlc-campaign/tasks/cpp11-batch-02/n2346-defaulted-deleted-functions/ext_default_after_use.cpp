struct S { S(); };
S::S() = default;
int main(){ S s; (void)s; return 0; }
