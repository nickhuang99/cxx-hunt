#include <chrono>
#include <concepts>
#include <format>
#include <string>
#include <string_view>
#include <type_traits>
namespace cmn {
using namespace std::literals;
template<typename... Args_>
struct FormatString final {
    std::format_string<Args_...> fmt;
    FormatString() = delete;
    consteval FormatString(std::string_view const fsv) : fmt{fsv} {
    }
};
inline namespace ops {
[[nodiscard]] consteval auto operator""_fmt(char const* const sz, std::size_t const n) {
    return std::string_view{sz, n};
}
} // namespace ops
inline constexpr auto foo = [](auto&&) static -> std::string_view { return ""sv; };
template<typename T>
concept IsStringable = requires(T const& x) {
    { cmn::foo(x) } -> std::same_as<std::string_view>; // NO CRASH if this line is the only one without the following line.
    { cmn::foo(x) } -> std::ranges::contiguous_range; // NO CRASH if this line is commented out.
};
template<IsStringable>
using AsStringView = std::string_view;
template<IsStringable... Stringables_>
[[nodiscard]] constexpr std::string format(FormatString<std::type_identity_t<AsStringView<Stringables_>>...> const& fmt,
    Stringables_ const&... args) {
    return std::vformat(fmt.fmt.get(), std::make_format_args(args...));
}
template<typename T>
concept IsSmartArrayValue = std::is_object_v<T>;
template<IsSmartArrayValue>
class SmartArray {
public:
    void emplace_test(auto&&... args) {
        (void)cmn::format("{}"_fmt, sizeof...(args));
    }
};
constexpr void get_utc_datetime(char (&buf)[128]) {
     std::format_to_n(&buf[0], 128, R"({:%F %T})"sv, std::chrono::system_clock::now()); // NO CRASH if this line is commented out
}
} // namespace cmn
