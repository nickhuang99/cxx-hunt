struct S { ~S() = delete("S may not be destroyed on the stack"); };
int main() { S s; return 0; }
