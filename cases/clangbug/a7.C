template<class T> void f(T t){}
template<> void f<decltype([]{ int z=0; })>(decltype([]{ int z=0; }) t){}
