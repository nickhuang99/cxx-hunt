std::vector<std::size_t> {
    []() {
        using U = T;
        return sizeof(U); // If replace U with T then code compiles.
    }()...
};