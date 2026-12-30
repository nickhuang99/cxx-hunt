template <typename> struct S;
template <typename T> using F = S<T>::template I<>;
template <typename T> using F = S<T>::I<double>;
