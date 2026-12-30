template <class>
struct Box {};

template <template <class> class>
concept Wrapper = true;

template <template <class> class... Fs>
concept WrappedPack = requires {
  []<template <class> class... Gs>()
    requires (Wrapper<Gs> && ...)
  {}.template operator()<Fs...>();
};

template <template <class> class... Fs>
struct Pipeline {};

template <template <class> class... Fs>
  requires WrappedPack<Fs...>
struct Pipeline<Fs...> {};

template <template <class> class... Fs>
  requires WrappedPack<Fs...> && (sizeof...(Fs) > 1)
struct Pipeline<Fs...> {};

Pipeline<Box, Box> p;
