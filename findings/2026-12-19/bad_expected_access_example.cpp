// cppreference / w/cpp/utility/expected/bad_expected_access — Example (draft)
// Requirement: C++23 <expected> (GCC11/clang17 lack it -- stdlib not implemented, not a bug).
// Design purpose: the exception thrown by std::expected::value() when the
// result holds an error — lets a caller recover the error value.
#include <cassert>
#include <expected>
#include <iostream>
#include <string>

int main()
{
    std::expected<int, std::string> e = std::unexpected("file not found");
    try {
        (void)e.value();                     // throws std::bad_expected_access
    } catch (const std::bad_expected_access<std::string>& ex) {
        std::cout << "error: " << ex.error() << '\n';
    }
    assert(e.error() == "file not found");
    return 0;
}
