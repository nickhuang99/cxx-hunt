#include <utility>

template<int K> struct Tag {};
template<int K> using TagPair = std::pair<Tag<K>, Tag<K>>;

TagPair p { Tag<0> {}, Tag<0> {} };
