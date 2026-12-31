template<class T> using A = const C&;
C(A<Ts>...) = default;
  // this is a default ctor or a copy ctor, depending on sizeof...(Ts)