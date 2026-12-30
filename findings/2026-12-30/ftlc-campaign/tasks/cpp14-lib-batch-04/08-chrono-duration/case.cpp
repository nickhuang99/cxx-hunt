// 08 std::chrono::duration (C++11, extended/constexpr in C++14): arithmetic, duration_cast, ratio units, literals-free
#include <chrono>
#include <cstdio>
#include <type_traits>

int main() {
    using namespace std::chrono;
    milliseconds ms(1500);
    seconds s = duration_cast<seconds>(ms);          // truncating cast
    bool lossless = (duration_cast<milliseconds>(s) == milliseconds(1000));
    duration<double> ds = ms;                        // implicit conversion to floating-point duration
    // arithmetic with mixed units: result unit is the common type
    auto sum = seconds(1) + milliseconds(500);
    bool sum_type = std::is_same<decltype(sum), milliseconds>::value;
    long long cnt = sum.count();
    // user-defined ratio unit
    using half_sec = duration<int, std::ratio<1, 2>>;
    half_sec hs(3);
    seconds hs_s = duration_cast<seconds>(hs);
    // comparison across units
    bool cmp = milliseconds(1000) == seconds(1);
    // duration::max / min / zero
    auto z = milliseconds::zero();
    // constexpr duration in C++14 (constexpr constructors since C++11 but duration_cast constexpr since C++14? not constexpr)
    constexpr seconds cs(7);
    // negative durations
    milliseconds neg(-2500);
    seconds neg_s = duration_cast<seconds>(neg);
    std::printf("s=%lld ds=%.3f loss=%d sum=%lld st=%d hs=%lld cmp=%d z=%lld cs=%lld neg=%lld\n",
                (long long)s.count(), ds.count(), int(lossless), cnt, int(sum_type),
                (long long)hs_s.count(), int(cmp), (long long)z.count(),
                (long long)cs.count(), (long long)neg_s.count());
    return 0;
}
