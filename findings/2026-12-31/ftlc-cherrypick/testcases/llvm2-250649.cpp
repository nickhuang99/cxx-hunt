template<class... T> struct O { template<T... Ns> struct I {}; };
template<int N, int... Is> void k(O<int, int, int>::I<N, Is..., 7>*) {}
template<int N, int... Is> void k(O<int, int, int>::I<Is..., N, 7>*) {}
