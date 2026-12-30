enum E { A = 1 }; enum F { B = 2 };
int x = A + B;   // C++26: arithmetic between different enum types is ill-formed
int main() { return 0; }
