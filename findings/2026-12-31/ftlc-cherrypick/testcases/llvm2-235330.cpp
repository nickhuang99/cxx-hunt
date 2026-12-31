template <class T> auto f(T) {}
template <class T> void f(T *);
void (*p)(int *) = &f;
