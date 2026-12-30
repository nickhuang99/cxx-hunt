// std::basic_filebuf copy assignment is deleted (C++11 [fstream.filebuf])
#include <fstream>
#include <type_traits>
#include <cstdio>
int main() {
    static_assert(!std::is_copy_assignable<std::filebuf>::value, "filebuf not CopyAssignable");
    static_assert(!std::is_copy_assignable<std::basic_filebuf<char> >::value, "filebuf not CopyAssignable");
    static_assert(std::is_move_assignable<std::filebuf>::value, "filebuf MoveAssignable");
    static_assert(!std::is_copy_constructible<std::filebuf>::value, "filebuf not CopyConstructible");
    std::printf("filebuf_copy_assignable=%d move_assignable=%d copy_constructible=%d\n",
                (int)std::is_copy_assignable<std::filebuf>::value,
                (int)std::is_move_assignable<std::filebuf>::value,
                (int)std::is_copy_constructible<std::filebuf>::value);
    return 0;
}
