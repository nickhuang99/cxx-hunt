#include <type_traits>
int main(){ return std::is_same<std::type_identity<int>::type, int>::value ? 0 : 1; }
