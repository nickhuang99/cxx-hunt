constexpr A(char const (&s) [length]) {
    for (int i = 0; i < length; ++i)
        str[i] = s[i];
}