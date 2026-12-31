#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index t1(typeid(int));
    std::type_index t2 = t1;                 // copy
    std::type_index t3(typeid(const int&));   // reference decays in typeid
    std::printf("copy_eq=%d ref_same=%d name_ok=%d\n",
        (int)(t1 == t2), (int)(t1 == t3),
        (int)(t1.name() == typeid(int).name()));
    return 0;
}
