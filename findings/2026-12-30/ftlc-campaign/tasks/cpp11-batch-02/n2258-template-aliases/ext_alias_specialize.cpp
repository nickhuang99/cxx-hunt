template<class T> struct B{T v;};
template<class T> using A = B<T>;
template<class T> using A<T*> = B<T>; // alias template cannot be partially specialised
int main(){A<int*> a; a.v=0; return 0;}
