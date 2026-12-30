template <typename, typename... Args> struct S {
  template <int... Is> S<S<Args...>::template Foo<Is>...>;
};
