template<class...> struct B {};
template<template<class> class TT = B, class U = int> struct Def { static constexpr bool partial = false; };
template<template<class> class TT> struct Def<TT, int> { static constexpr bool partial = true; };

#ifdef MENTION_DEFAULT_FIRST
void mention(Def<>*);
#endif
static_assert(Def<B, int>::partial, "written arguments select the partial specialization");
static_assert(Def<>::partial, "Def<> is Def<B, int>");
