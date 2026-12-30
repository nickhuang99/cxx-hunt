#include <type_traits>
struct F { int operator()(double) const; };
struct Incomplete;
static_assert(std::is_same<std::result_of<F(Incomplete&)>::type, int>::value, "x");
int main(){return 0;}
