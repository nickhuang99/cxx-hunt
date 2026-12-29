// P2589R1 static operator[]
#include <cstdio>
struct A { static const char* operator[](int i) { return i == 0 ? "zero" : "other"; } };
int main() { std::printf("%s %s\n", A{}[0], A::operator[](1)); }
