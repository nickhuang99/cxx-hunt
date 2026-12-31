template<typename T, T>
struct A {};

template<template<typename T, auto> typename>
int x;

int main() {
	x<A>;
}
