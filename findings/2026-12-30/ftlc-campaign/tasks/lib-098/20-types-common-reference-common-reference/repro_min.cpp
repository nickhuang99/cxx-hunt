#include <type_traits>
int main(){ return std::is_same<std::common_reference<int&, int&>::type, int&>::value ? 0 : 1; }
