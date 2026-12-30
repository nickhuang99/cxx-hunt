typedef decltype(nullptr) nullptr_t;
template <class T> struct A { };
template <typename T> auto g(T t) -> decltype(g(new A<T>))
{
  return nullptr;
}
template <> nullptr_t g(A<nullptr_t>)
{
  return nullptr;
}
