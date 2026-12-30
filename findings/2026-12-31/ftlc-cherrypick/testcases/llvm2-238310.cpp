template<typename T>
int mig() requires (sizeof(T)==[](){return 4;}()) {}
template int mig<int>();

template<typename T>
int get() requires (sizeof(T)==[](){return 4;}()) {}
template int get<int>();
