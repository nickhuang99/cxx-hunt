const int& f() { return 42; }
struct S { int x; };
const int& g() { return S{1}.x; }
int&& h() { return 1 + 1; }
int main() { return 0; }
