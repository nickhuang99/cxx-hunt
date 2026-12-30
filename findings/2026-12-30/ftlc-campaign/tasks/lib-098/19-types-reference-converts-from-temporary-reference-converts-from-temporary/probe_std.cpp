#include <type_traits>
int main(){ return std::reference_converts_from_temporary<const int&, int>::value ? 0 : 1; }
