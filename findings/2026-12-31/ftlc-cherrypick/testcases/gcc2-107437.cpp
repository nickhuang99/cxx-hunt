std::invoke([]<typename T>(auto N, std::type_identity<T>)
{
    using vector_type = std::array<T, N>;
    static_assert(N == std::tuple_size_v<vector_type>);
    std::invoke([]<std::size_t... i>(std::index_sequence<i...>)
    {
        static_assert(std::conjunction_v<std::is_same<std::tuple_element_t<i, vector_type>, T>...>);
    }, std::make_index_sequence<N>{});
}, std::integral_constant<std::size_t, 3>{}, std::type_identity<int>{});