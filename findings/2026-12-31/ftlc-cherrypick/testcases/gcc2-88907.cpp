#include <utility>
template<class T, int... Ns>
class Base
{
};

template<class... Ts, int... Ns>
void error(Base<Ts, Ns...> const &... args)
{
}

template<class... Ts,
    class = std::enable_if_t<
        std::conjunction<std::is_class<std::remove_reference_t<Ts>>...>{}>>
void error(Ts &&... args)
{
}

int main()
{
    Base<int, 4, 4> const a;
    error(a);
}
