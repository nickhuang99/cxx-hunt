STD = 'C++17'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("header-filesystem", "header <filesystem>", "C++17", "<filesystem> 头可用：path 基本",
"""// header <filesystem> (C++17) — %(P)sheader/filesystem.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p("a/b.txt"); printf("%s %d\\n", p.filename().string().c_str(), (int)p.has_extension()); return 0; }"""),
("header-execution", "header <execution>", "C++17", "<execution> 头可用：seq 策略 + is_execution_policy",
"""// header <execution> (C++17) — %(P)sheader/execution.html
#include <execution>
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2}; std::sort(std::execution::seq, v.begin(), v.end());
  printf("%d %d\\n", v[0], (int)std::is_execution_policy_v<decltype(std::execution::seq)>); return 0; }"""),
("io", "io library", "C++17", "I/O 库页：iostream 输出与流状态",
"""// I/O library (C++17) — %(P)sio.html
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << 42 << ':' << 3.5; printf("%s\\n", os.str().c_str()); return 0; }"""),
("is-fifo", "is_fifo", "C++17", "filesystem::is_fifo 对不存在路径返回 false",
"""// std::filesystem::is_fifo (C++17) — %(P)sfilesystem/is_fifo.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_fifo(fs::path("/no/such/ftlc"), ec);
  printf("%d %d\\n", (int)r, (int)(bool)ec); return 0; }"""),
("is-other", "is_other", "C++17", "filesystem::is_other 对不存在路径返回 false",
"""// std::filesystem::is_other (C++17) — %(P)sfilesystem/is_other.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_other(fs::path("/no/such/ftlc"), ec);
  printf("%d %d\\n", (int)r, (int)(bool)ec); return 0; }"""),
("is-regular-file", "is_regular_file", "C++17", "filesystem::is_regular_file 对 /etc/hostname 或 / 判定",
"""// std::filesystem::is_regular_file (C++17) — %(P)sfilesystem/is_regular_file.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_regular_file(fs::path("/"), ec);
  printf("%d %d\\n", (int)r, (int)(bool)ec); return 0; }"""),
("is-socket", "is_socket", "C++17", "filesystem::is_socket 对不存在路径 false",
"""// std::filesystem::is_socket (C++17) — %(P)sfilesystem/is_socket.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_socket(fs::path("/no/such/ftlc"), ec);
  printf("%d %d\\n", (int)r, (int)(bool)ec); return 0; }"""),
("is-symlink", "is_symlink", "C++17", "filesystem::is_symlink 对不存在路径 false",
"""// std::filesystem::is_symlink (C++17) — %(P)sfilesystem/is_symlink.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_symlink(fs::path("/no/such/ftlc"), ec);
  printf("%d %d\\n", (int)r, (int)(bool)ec); return 0; }"""),
("status-known", "status_known", "C++17", "filesystem::status_known(file_status)",
"""// std::filesystem::status_known (C++17) — %(P)sfilesystem/status_known.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status a(fs::file_type::regular), b(fs::file_type::none), c;
  printf("%d %d %d\\n", (int)fs::status_known(a), (int)fs::status_known(b), (int)fs::status_known(c)); return 0; }"""),
("byte", "byte", "C++17", "std::byte 位运算与转整数",
"""// std::byte (C++17) — %(P)stypes/byte.html
#include <cstddef>
#include <cstdio>
int main(){ std::byte b{0x0f}; std::byte c = b << 4; std::byte d = b | std::byte{0x10};
  printf("%d %d %d\\n", (int)std::to_integer<int>(b), (int)std::to_integer<int>(c), (int)std::to_integer<int>(d)); return 0; }"""),
("iterator-empty", "empty", "C++17", "std::empty 容器/数组",
"""// std::empty (C++17) — %(P)siterator/empty.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v; int a[2]={1,2};
  printf("%d %d\\n", (int)std::empty(v), (int)std::empty(a)); return 0; }"""),
("iterator-data", "data", "C++17", "std::data 容器/数组",
"""// std::data (C++17) — %(P)siterator/data.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{4,5,6}; int a[3]={7,8,9};
  printf("%d %d\\n", *std::data(v), *std::data(a)); return 0; }"""),
("is-aggregate", "is_aggregate", "C++17", "is_aggregate 聚合/非聚合",
"""// std::is_aggregate (C++17) — %(P)stypes/is_aggregate.html
#include <type_traits>
#include <cstdio>
struct Agg { int a; int b; };
struct NonAgg { NonAgg(){} int a; };
int main(){ printf("%d %d %d\\n", (int)std::is_aggregate<Agg>::value, (int)std::is_aggregate<NonAgg>::value, (int)std::is_aggregate<int>::value); return 0; }"""),
("huor", "has_unique_object_representations", "C++17", "has_unique_object_representations 基本类型",
"""// std::has_unique_object_representations (C++17) — %(P)stypes/has_unique_object_representations.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d %d\\n", (int)std::has_unique_object_representations<int>::value,
  (int)std::has_unique_object_representations<float>::value, (int)std::has_unique_object_representations<bool>::value,
  (int)std::has_unique_object_representations<unsigned char>::value); return 0; }"""),
("integral-constant", "integral_constant", "C++17", "integral_constant 值与类型",
"""// std::integral_constant (C++17) — %(P)stypes/integral_constant.html
#include <type_traits>
#include <cstdio>
int main(){ std::integral_constant<int,5> ic; printf("%d %d %d\\n", ic.value, (int)ic(), (int)std::is_same<std::integral_constant<int,5>, std::integral_constant<int,5>>::value); return 0; }"""),
("conjunction", "conjunction", "C++17", "conjunction 短路求值",
"""// std::conjunction (C++17) — %(P)stypes/conjunction.html
#include <type_traits>
#include <cstdio>
template<class T> struct HasX : std::false_type {};
int main(){ printf("%d %d\\n", (int)std::conjunction<std::true_type, HasX<int>>::value,
  (int)std::conjunction<std::true_type, std::true_type>::value); return 0; }"""),
("disjunction", "disjunction", "C++17", "disjunction 短路求值",
"""// std::disjunction (C++17) — %(P)stypes/disjunction.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::disjunction<std::false_type, std::true_type>::value,
  (int)std::disjunction<std::false_type, std::false_type>::value); return 0; }"""),
("negation", "negation", "C++17", "negation 取反",
"""// std::negation (C++17) — %(P)stypes/negation.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::negation<std::true_type>::value, (int)std::negation<std::false_type>::value); return 0; }"""),
("is-swappable", "is_swappable", "C++17", "is_swappable / is_nothrow_swappable",
"""// std::is_swappable (C++17) — %(P)stypes/is_swappable.html
#include <type_traits>
#include <cstdio>
struct NoSwap { NoSwap(NoSwap&&) = delete; };
int main(){ printf("%d %d %d %d\\n", (int)std::is_swappable<int>::value, (int)std::is_nothrow_swappable<int>::value,
  (int)std::is_swappable<NoSwap>::value, (int)std::is_swappable_with<int&, int&>::value); return 0; }"""),
("is-invocable", "is_invocable", "C++17", "is_invocable / is_invocable_r",
"""// std::is_invocable (C++17) — %(P)stypes/is_invocable.html
#include <type_traits>
#include <cstdio>
int f(int); double g(int);
int main(){ printf("%d %d %d %d\\n", (int)std::is_invocable<decltype(f), int>::value,
  (int)std::is_invocable<decltype(f), double>::value, (int)std::is_invocable_r<int, decltype(g), int>::value,
  (int)std::is_invocable_r<int, decltype(f), const char*>::value); return 0; }"""),
]
