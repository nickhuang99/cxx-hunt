// P2953R5 adding restrictions to defaulted assignment operator functions
struct S { const int x = 0; S& operator=(const S&) = default; };
int main(){ S a; S b; a = b; }
