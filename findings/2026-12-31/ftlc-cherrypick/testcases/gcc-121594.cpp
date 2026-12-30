#include <tuple>
#include <string_view>
int main() {
    using namespace std::literals;
    template for(constexpr auto e : std::make_tuple(1, true, "asd"sv)) {
        
    }
}
