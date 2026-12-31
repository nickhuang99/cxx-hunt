#include <cstdint>
#include <ranges>
#include <iterator>

inline constexpr char scg_base64FromBinaryTable[64] =
{
    'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
    'Q','R','S','T','U','V','W','X','Y','Z','a','b','c','d','e','f',
    'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v',
    'w','x','y','z','0','1','2','3','4','5','6','7','8','9','+','/'
};

template<std::ranges::input_range RANGE_T, std::output_iterator<char> OUTPUTITER_T>
OUTPUTITER_T transform_binary_to_base64(RANGE_T&& range, OUTPUTITER_T dest) noexcept
{
    auto first = std::ranges::begin(range);
    auto const last = std::ranges::end(range);

    std::uint32_t buffer = 0;
    unsigned int  bitsRemaining = 0;
    for (; first != last; ++first)
    {
        buffer = (buffer << 8) | static_cast<std::uint8_t>(*first);
        bitsRemaining += 8;
        while (bitsRemaining >= 6)
        {
            *dest = scg_base64FromBinaryTable[(buffer >> (bitsRemaining - 6)) & 0x3f];
            bitsRemaining -= 6;
            ++dest;
        }
    }
    return dest;
}

int main()
{
    std::uint8_t digest[20] = {};
    char encoded[28];
    return static_cast<int>(transform_binary_to_base64(digest, encoded) - encoded);
}
