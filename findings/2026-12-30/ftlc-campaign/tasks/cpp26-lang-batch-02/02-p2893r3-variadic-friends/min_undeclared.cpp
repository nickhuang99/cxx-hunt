// friend class A, B; names B without any prior declaration: ill-formed in all C++
// (elaborated-type-specifier friend class B; DOES forward-declare -- but only when it is
//  the whole specifier; in the comma list 'B' is a simple-type-specifier, no declaration)
struct Y { friend class A, B; private: int x = 7; };
int main() { return 0; }
