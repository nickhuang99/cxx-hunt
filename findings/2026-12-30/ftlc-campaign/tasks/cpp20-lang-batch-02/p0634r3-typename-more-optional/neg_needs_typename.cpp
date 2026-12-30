// P0634R3 counter-example: `typename` is NOT optional where the qualified-id
// can name a non-type.  In a template body `T::type` in an expression is
// still required to be spelled `typename T::type`.  This translation unit is
// deliberately ill-formed: gcc/clang report "missing 'typename'".
template <class T> struct S { using type = int; };

template <class T>
int g() { S<T>::type x = 3; return x; }

int main() { return g<int>(); }
