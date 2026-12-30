template <bool Const>
struct iterator {
    always_int<Const> inner = always_int<Const>();
};