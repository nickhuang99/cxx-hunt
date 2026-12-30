// Negative probe for P1946R0: [class.compare.default]/1.3 allows a defaulted comparison to have
// "two parameters of type const C& or two parameters of type C". For a MEMBER defaulted ==,
// the implicit object parameter is the first parameter, so the explicit parameter must be const C&.
// `bool operator==(S) const = default;` mixes const S& with S  -> ill-formed.
#include <cstdio>
struct S { int v; bool operator==(S) const = default; };
int main(){ S a{1}, b{1}; printf("%d\n", a == b); return 0; }
