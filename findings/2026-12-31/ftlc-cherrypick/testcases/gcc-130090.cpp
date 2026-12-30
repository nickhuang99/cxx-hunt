namespace n { enum E { e = 1 }; }
template <class T> int f (T) { return n::e + n::e; }
namespace n { int operator+ (E, E) { return 7; } }
int main () { return f (0) != 2; }
