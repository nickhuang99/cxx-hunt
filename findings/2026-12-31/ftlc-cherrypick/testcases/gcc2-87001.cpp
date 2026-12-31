template<template<typeof(void(T))... x> class U>
struct Y {
    template<typeof(void(T))... f>
    using type = U<f...>;
};