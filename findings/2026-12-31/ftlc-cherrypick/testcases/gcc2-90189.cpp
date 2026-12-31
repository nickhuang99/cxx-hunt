template<typename>
struct any;
template<typename T>
using any_t = typename any<T>::type;
template<typename... type>
struct str { any_t<any_t<str<type...>>> func(); };