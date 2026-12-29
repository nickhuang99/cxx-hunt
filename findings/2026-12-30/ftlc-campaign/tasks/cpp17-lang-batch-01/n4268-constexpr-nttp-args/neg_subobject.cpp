int arr[3] = {1,2,3};
template<const int* P> struct X { static int get(){ return *P; } };
int main(){ return X<&arr[2]>::get() == 3 ? 0 : 1; }
