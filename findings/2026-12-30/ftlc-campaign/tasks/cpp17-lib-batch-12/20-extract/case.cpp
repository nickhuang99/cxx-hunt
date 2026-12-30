// extract (map, page row 2): the node-handle ownership contract.
// - extract invalidates no reference to other elements
// - key() is mutable only while the handle owns the node
// - insert(node) returns insert_return_type; on duplicate the node stays populated
// - node_type is move-only, default-constructible (empty handle)
#include <cstdio>
#include <map>
#include <string>
#include <type_traits>
int main() {
    using M = std::map<int, std::string>;
    static_assert(!std::is_copy_constructible_v<M::node_type>);
    static_assert(std::is_move_constructible_v<M::node_type>);
    static_assert(std::is_default_constructible_v<M::node_type>);
    M m{{2, "two"}, {4, "four"}};
    auto nh = m.extract(2);
    nh.key() = 3;
    auto ret = m.insert(std::move(nh));
    printf("ins=%d key=%d val=%s size=%zu\n", (int)ret.inserted, ret.position->first, ret.position->second.c_str(), m.size());
    auto nh2 = m.extract(4);
    nh2.key() = 3;                                  // collides with the key just inserted
    auto ret2 = m.insert(std::move(nh2));
    printf("dup ins=%d pos=%d node_empty=%d size=%zu\n", (int)ret2.inserted, ret2.position->first, (int)ret2.node.empty(), m.size());
    auto nh3 = m.extract(99);
    printf("miss node_empty=%d size=%zu\n", (int)nh3.empty(), m.size());
    return 0;
}
