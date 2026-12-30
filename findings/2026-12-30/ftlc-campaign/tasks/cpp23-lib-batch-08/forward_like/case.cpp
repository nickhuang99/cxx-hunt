#include <utility>
#include <type_traits>
#include <string>
#include <cstdio>
struct Box { std::string s = "box"; };
template<class T, class U>
constexpr auto&& fwd_like(T&& x, U&& u){
    return std::forward_like<T>(u);
}
int main(){
    Box b;
    // value-category + cv preservation
    static_assert(std::is_same_v<decltype(std::forward_like<Box&>(b)), Box&>);
    static_assert(std::is_same_v<decltype(std::forward_like<const Box&>(b)), const Box&>);
    static_assert(std::is_same_v<decltype(std::forward_like<Box>(b)), Box&&>);
    static_assert(std::is_same_v<decltype(std::forward_like<Box&&>(b)), Box&&>);
    static_assert(std::is_same_v<decltype(std::forward_like<const Box>(b)), const Box&&>);
    auto& r = fwd_like(b, b.s);
    static_assert(std::is_same_v<decltype(r), std::string&>);
    r += "!";
    std::string s = fwd_like(std::move(b), b.s); // moves the member
    std::printf("%s|%s\n", s.c_str(), b.s.c_str());
}
