// P0429R9: <flat_map> (and <flat_set>)
#include <flat_map>
#include <flat_set>
#include <string>
#include <cstdio>
#include <utility>
#include <iterator>
#include <type_traits>

int main() {
    std::flat_map<int, std::string> fm{{3, "c"}, {1, "a"}, {2, "b"}};
    std::string order;
    for (auto&& [k, v] : fm) { order += char('0' + k); order += v; order += ' '; }
    fm.insert_or_assign(2, "bee");
    auto it = fm.find(2);
    auto& ks = fm.keys();
    static_assert(std::is_same_v<std::flat_map<int, int>::iterator::reference,
                                 std::pair<const int&, int&>>);
    std::printf("order=[%s] it=%d,%s keys0=%d size=%zu\n",
                order.c_str(), it->first, it->second.c_str(), ks[0], fm.size());
    std::flat_set<int> fs{5, 3, 1};
    std::printf("fs=%zu first=%d last=%d\n", fs.size(), *fs.begin(), *std::prev(fs.end()));
    return 0;
}
