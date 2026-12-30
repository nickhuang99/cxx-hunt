// minimal repro: defaulted copy assignment operator taking X by value — ill-formed per [dcl.fct.def.default]/2
struct X { X& operator=(X) = default; };
int main() { X a, b; a = b; return 0; }
