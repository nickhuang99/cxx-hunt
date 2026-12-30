struct DataWithVariant {
    using Member = std::variant<int, float>;
    Member d;
};
auto d = DataWithVariant{};