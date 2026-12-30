template <typename T>
concept SmallType = requires { new int[-(int)sizeof(T) + 3]; };

int main() {
    static_assert(!SmallType<int>);
    return 0;
}
