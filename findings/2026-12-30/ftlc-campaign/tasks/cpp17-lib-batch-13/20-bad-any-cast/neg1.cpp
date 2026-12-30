// neg1: any_cast<T>(const any&) value form returns T by value -> not assignable
#include <any>
int main(){ std::any a = 1; std::any_cast<int>(a) = 2; return 0; }
