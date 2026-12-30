
#include<iostream>

template <class T> struct S {
void foo(){
auto f = [&] {
f();
};
f();
}
};

int main() {
S<float> test;
// test.foo();
}