template<typename... B>
struct cls {
  template<typename... T>
  using nested = typename cls<T...>::template nested<T...>;
};
cls<>::nested<> v;
