#include <concepts>
template<class T>
concept IsLambda=requires(T t){
    {t}->std::convertible_to<decltype(+[]{})>;
};
template<IsLambda T>
void foo(T t){ t();}
template<>
void foo<decltype(+[]{})>(decltype(+[]{}) t){ t(); }
int main(){}
