# issue-draft · std::hash<std::chrono::year_month_weekday> — known #1342 (no new issue)

**Status**: DUPLICATE of open issue #1342 (https://github.com/rysana-os/ftlc/issues/1342) — "C++26: std::hash has no specialization for std::chrono value classes (P2592R3, rejects-valid)". Kept as per-type evidence; HP should NOT file a new issue, instead append this type to #1342's list.

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Flags**: `-std=c++26 -O0`

## Minimal repro (`min.cpp`)
```cpp
#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::year_month_weekday>{}(std::chrono::year_month_weekday{std::chrono::year{2026}, std::chrono::month{1}, std::chrono::weekday_indexed{std::chrono::weekday{1}, 1}});
}
```
## Observed
- gcc 16.2.0: cc=0 run=0, stdout `eq=1 noexcept=1~ok=1~ md5=93e00550042884305ade28fbc04603ff`
- clang 23.1.7 (libstdc++11 headers): cc=1 (old header); CTL clang23+gcc16 headers: cc=0 same output as gcc
- ftlc 0.5.5: cc=1 `/home/nick/workspace/01a2c583-f0bb-73a8-bb40-51f465b08eca/findings/2026-12-30/ftlc-campaign/tasks/cpp26-lib-batch-05/20-hash-year_month_weekday/case.cpp:6:46: error: std::hash has no specialization for 'std::chrono::year_month_weekday'`
## Expected
ISO C++26 [time.hash] / P2592R3: `template<> struct hash<chrono-type>` enabled, `operator()` noexcept.
