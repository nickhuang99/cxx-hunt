struct X { X& operator=(X) = default; };
int main() { X a, b; a = b; return 0; }
