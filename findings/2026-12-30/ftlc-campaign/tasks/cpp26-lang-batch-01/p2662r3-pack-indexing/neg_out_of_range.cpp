template<int... Is> int f() { return Is...[2]; }
int main() { return f<1, 2>(); }
