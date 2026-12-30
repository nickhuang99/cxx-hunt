// minimal: <=> accepted under -std=c++17 (token is C++20, [lex.operators]/[over.binary])
int main() { int a = 1, b = 2; auto c = a <=> b; return (int)c; }
