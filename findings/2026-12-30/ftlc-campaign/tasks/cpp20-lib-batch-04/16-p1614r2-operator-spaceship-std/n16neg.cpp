#include <compare>
struct A{ int x; auto operator<=>(const A&) const = default; };
int main(){ A a{1},b{2}; return (a<=>b) < 0; }
