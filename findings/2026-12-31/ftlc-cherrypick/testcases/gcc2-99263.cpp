#include <iostream>
struct A{
    ~A(){}
};
int main(){
    std::cout<< typeid(A::~A).name();
}
