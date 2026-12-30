template<class T> struct D { template<class U> int h(U*) { return 0; } };
template<bool B> struct I { static constexpr bool value = B; };
