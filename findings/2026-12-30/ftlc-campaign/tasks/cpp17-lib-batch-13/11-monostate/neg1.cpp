// neg1: monostate is not constructible from an int
#include <variant>
int main(){ std::monostate m(1); return 0; }
