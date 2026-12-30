// basic_ostream copy assignment is protected+deleted (C++11 [ostream])
#include <ostream>
#include <sstream>
#include <type_traits>
#include <cstdio>
int main() {
    static_assert(!std::is_copy_assignable<std::ostream>::value, "ostream not CopyAssignable");
    static_assert(!std::is_copy_assignable<std::ostringstream>::value, "ostringstream not CopyAssignable");
    static_assert(std::is_move_assignable<std::ostringstream>::value, "ostringstream MoveAssignable");
    std::printf("ostream_copy_assignable=%d oss_copy_assignable=%d oss_move_assignable=%d\n",
                (int)std::is_copy_assignable<std::ostream>::value,
                (int)std::is_copy_assignable<std::ostringstream>::value,
                (int)std::is_move_assignable<std::ostringstream>::value);
    return 0;
}
