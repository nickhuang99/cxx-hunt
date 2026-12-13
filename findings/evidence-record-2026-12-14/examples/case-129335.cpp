template<class T, int N> struct Span {};
template<class T, int M> struct Ref {};
template<class T, int N, class R> struct Base { Base(Span<T,N>) {} };
template<int M> struct Outer {
  template<class T, int N> struct Io : Base<T,N,Ref<T,M>> {
    using Base<T,N,Ref<T,M>>::Base;
  };
  template<class T, int N> Io(Span<T,N>) -> Io<T,N>;
};
int main() { Outer<1>::Io<int,2> x{Span<int,2>{}}; (void)x; }
