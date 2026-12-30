#include <type_traits>
int main(){ return std::has_unique_object_representations<int>::value ? 0 : 1; }
