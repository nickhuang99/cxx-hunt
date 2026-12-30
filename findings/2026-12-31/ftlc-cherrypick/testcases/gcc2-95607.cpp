template<typename T> int f(T, T = "") ;
int f(...) ;

template<typename T>
concept has_f = requires (T v) { f(v); };
