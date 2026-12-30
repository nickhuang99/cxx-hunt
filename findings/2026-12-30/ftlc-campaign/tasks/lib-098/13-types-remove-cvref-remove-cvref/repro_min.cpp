#include <type_traits>
int main(){ return std::is_same<std::remove_cvref<const int&>::type, int>::value ? 0 : 1; }
