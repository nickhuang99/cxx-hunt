enum E { A = 1 };
double d = A + 1.5;   // C++26: enum + floating-point is ill-formed
int main() { return 0; }
