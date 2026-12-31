template<typename U>
  tuple(U&& u)
  : T(forward<U>(u))
  { }