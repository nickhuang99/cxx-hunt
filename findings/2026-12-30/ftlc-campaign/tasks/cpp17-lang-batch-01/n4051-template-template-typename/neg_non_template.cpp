struct NotT { int x; };
template<template<typename> typename C> struct W { int a; };
int main(){ W<NotT> w; return w.a; }
