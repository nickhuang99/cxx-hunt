template<class T> struct W {};
template<class T> struct D1 { using type = W<T>; };
template<class T> struct D2 { using type = typename D1<typename D1<T>::type>::type; };
template<class T> struct D3 { using type = typename D2<typename D2<T>::type>::type; };
template<class T> struct D4 { using type = typename D3<typename D3<T>::type>::type; };
template<class T> struct D5 { using type = typename D4<typename D4<T>::type>::type; };
template<class T> struct D6 { using type = typename D5<typename D5<T>::type>::type; };
template<class T> struct D7 { using type = typename D6<typename D6<T>::type>::type; };
template<class T> struct D8 { using type = typename D7<typename D7<T>::type>::type; };
template<class T> struct D9 { using type = typename D8<typename D8<T>::type>::type; };
template<class T> struct D10 { using type = typename D9<typename D9<T>::type>::type; };
template<class T> struct D11 { using type = typename D10<typename D10<T>::type>::type; };
template<class T> struct D12 { using type = typename D11<typename D11<T>::type>::type; };
template<class T> struct D13 { using type = typename D12<typename D12<T>::type>::type; };
template<class T> struct D14 { using type = typename D13<typename D13<T>::type>::type; };
D14<int>::type* p = 0;   // W nested 8192 times
int i = p;
