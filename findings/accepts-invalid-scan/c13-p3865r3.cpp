// P3865R3 CTAD for type template template parameters ; clang official: No
template<template<class> class TT> struct A { TT<int> t; };
int main(){ A a = A<int>{}; }
