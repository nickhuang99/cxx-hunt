#include <type_traits>

template<typename T>
struct is_vector : std::false_type {};

template<bool bThrowException = true>
class CParameterProxy
{
public:
    template<typename T,
             typename std::enable_if<
                 !std::is_enum<T>::value &&
                 !is_vector<T>::value,
                 int
             >::type = 0>
    inline operator T() const noexcept(!bThrowException);
};

template<bool bThrowException>
template<typename T,
         typename std::enable_if<
             (!std::is_enum<T>::value &&   // remove the round bracket here..
              !is_vector<T>::value),       // .. and here to make it work for clang
             int
         >::type>
inline CParameterProxy<bThrowException>::operator T() const
    noexcept(!bThrowException)
{
    return T{};
}
