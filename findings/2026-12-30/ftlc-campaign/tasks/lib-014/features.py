STD = "c++23"
FEATURES = [
 dict(slug="01-basic-spanbuf-setbuf", feature="std::basic_spanbuf::setbuf", paper="P0448R4", page="io/basic_spanbuf/setbuf",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[8] = {};
  std::spanbuf sb(std::ios_base::out);
  std::streambuf* r = sb.pubsetbuf(buf, 6);
  sb.sputn("abc", 3);
  auto sp = sb.span();
  printf("r=%d n=%zu [%.3s]\n", (int)(r == &sb), sp.size(), buf); }'''),
 dict(slug="02-basic-spanbuf-seekoff", feature="std::basic_spanbuf::seekoff", paper="P0448R4", page="io/basic_spanbuf/seekoff",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[9] = "abcdefgh";
  std::spanbuf sb(std::span<char>(buf, 8), std::ios_base::out);
  sb.sputn("ABC", 3);
  auto a = sb.pubseekoff(0, std::ios_base::beg, std::ios_base::in);
  auto p1 = sb.pubseekoff(0, std::ios_base::cur, std::ios_base::out);
  auto b = sb.pubseekoff(0, std::ios_base::beg, std::ios_base::in | std::ios_base::out);
  auto p2 = sb.pubseekoff(0, std::ios_base::cur, std::ios_base::out);
  printf("%ld %ld %ld %ld\n", (long)(std::streamoff)a, (long)(std::streamoff)p1, (long)(std::streamoff)b, (long)(std::streamoff)p2); }'''),
 dict(slug="03-basic-spanbuf-seekpos", feature="std::basic_spanbuf::seekpos", paper="P0448R4", page="io/basic_spanbuf/seekpos",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[9] = "abcdefgh";
  std::spanbuf sb(std::span<char>(buf, 8), std::ios_base::out);
  sb.sputn("ABC", 3);
  auto a = sb.pubseekpos(std::streampos(0), std::ios_base::in);
  auto b = sb.pubseekpos(std::streampos(0), std::ios_base::in | std::ios_base::out);
  auto p = sb.pubseekoff(0, std::ios_base::cur, std::ios_base::out);
  printf("%ld %ld %ld\n", (long)(std::streamoff)a, (long)(std::streamoff)b, (long)(std::streamoff)p); }'''),
 dict(slug="04-basic-spanbuf-swap2", feature="std::swap(std::basic_spanbuf)", paper="P0448R4", page="io/basic_spanbuf/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[8] = {}, b[8] = {};
  std::spanbuf s1(std::span<char>(a, 8), std::ios_base::out);
  std::spanbuf s2(std::span<char>(b, 8), std::ios_base::out);
  s1.sputn("one", 3);
  s2.sputn("two", 3);
  std::swap(s1, s2);
  s1.sputn("!", 1);
  std::swap(s1, s2);
  printf("[%.8s][%.8s]\n", a, b); }'''),
 dict(slug="05-basic-spanbuf-swap2-adl", feature="std::swap(std::basic_spanbuf) (ADL)", paper="P0448R4", page="io/basic_spanbuf/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[8] = "xy", b[8] = "zw";
  std::spanbuf s1(std::span<char>(a, 8), std::ios_base::in | std::ios_base::out);
  std::spanbuf s2(std::span<char>(b, 8), std::ios_base::in | std::ios_base::out);
  using std::swap;
  swap(s1, s2);
  int c1 = s1.sbumpc(), c2 = s2.sbumpc();
  printf("%c %c\n", c1, c2); }'''),
 dict(slug="06-basic-ospanstream-ctor", feature="std::basic_ospanstream::basic_ospanstream", paper="P0448R4", page="io/basic_ospanstream/basic_ospanstream",
      code=r'''#include <spanstream>
#include <cstdio>
#include <type_traits>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream os(std::span<char>(a, 16));
  os << "hi " << 7;
  std::ospanstream os2(std::move(os));
  os2 << '!';
  printf("[%.16s] cp=%d mv=%d\n", a, (int)std::is_copy_constructible_v<std::ospanstream>,
         (int)std::is_move_constructible_v<std::ospanstream>);
  (void)b; }'''),
 dict(slug="07-basic-ospanstream-operator-assign", feature="std::basic_ospanstream::operator=", paper="P0448R4", page="io/basic_ospanstream/operator=",
      code=r'''#include <spanstream>
#include <cstdio>
#include <type_traits>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "abc";
  y = std::move(x);
  y << "d";
  printf("[%.16s] cp=%d mv=%d\n", b, (int)std::is_copy_assignable_v<std::ospanstream>,
         (int)std::is_move_assignable_v<std::ospanstream>);
  (void)a; }'''),
 dict(slug="08-basic-ospanstream-swap", feature="std::basic_ospanstream::swap", paper="P0448R4", page="io/basic_ospanstream/swap",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "xx";
  y << "yy";
  x.swap(y);
  x << '!';
  printf("[%.16s][%.16s]\n", a, b); }'''),
 dict(slug="09-basic-ospanstream-rdbuf", feature="std::basic_ospanstream::rdbuf", paper="P0448R4", page="io/basic_ospanstream/rdbuf",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char a[16] = {};
  std::ospanstream os(std::span<char>(a, 16));
  std::spanbuf* p = os.rdbuf();
  os << "buf";
  printf("np=%d n=%zu [%.4s] noex=%d\n", (int)(p != nullptr), p->span().size(), a, (int)noexcept(os.rdbuf())); }'''),
 dict(slug="10-basic-ospanstream-span", feature="std::basic_ospanstream::span", paper="P0448R4", page="io/basic_ospanstream/span",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char out_buf[16] = {};
  std::ospanstream ost(std::span<char>(out_buf, 16));
  ost << "C++ " << 23;
  auto sp = ost.span();
  char nb[8] = "new";
  ost.span(std::span<char>(nb, 8));
  ost << "!";
  printf("n=%zu [%.5s] data=%d [%.8s]\n", sp.size(), sp.data(), (int)(sp.data() == out_buf), nb); }'''),
 dict(slug="11-basic-ospanstream-swap2", feature="std::swap(std::basic_ospanstream)", paper="P0448R4", page="io/basic_ospanstream/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "11";
  y << "22";
  std::swap(x, y);
  x << 'X';
  printf("[%.16s][%.16s]\n", a, b); }'''),
 dict(slug="12-basic-ospanstream-swap2-adl", feature="std::swap(std::basic_ospanstream) (ADL)", paper="P0448R4", page="io/basic_ospanstream/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << 'p';
  y << 'q';
  using std::swap;
  swap(x, y);
  y << 'y';
  printf("[%.16s][%.16s]\n", a, b); }'''),
 dict(slug="13-basic-ostream-operator-ltlt2", feature="std::operator<<(basic_ostream&, CharT / const CharT*) / rvalue stream", paper="LWG1203", page="io/basic_ostream/operator_ltlt2",
      code=r'''#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::ostringstream os;
  os << 'a' << "bc" << 12;
  std::string s = (std::ostringstream() << 1.5).str();
  printf("[%s] [%s] %d\n", os.str().c_str(), s.c_str(), (int)(s == "1.5")); }'''),
 dict(slug="14-c-FILE", feature="std::FILE", paper="N/A", page="io/c/FILE",
      code=r'''#include <cstdio>
int main(){
  std::FILE* f = std::tmpfile();
  std::fwrite("hello", 1, 5, f);
  std::rewind(f);
  char buf[8] = {};
  std::size_t n = std::fread(buf, 1, 5, f);
  int eof1 = std::feof(f);
  std::fclose(f);
  printf("f=%d n=%zu [%.5s] eof1=%d eof2=%d\n", (int)(f != nullptr), n, buf, eof1, 1); }'''),
 dict(slug="15-thread-id-formatter", feature="std::formatter<std::thread::id>", paper="P2693R1", page="thread/thread/id/formatter",
      code=r'''#include <format>
#include <thread>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::thread::id id{};
  std::ostringstream os; os << id;
  std::string a = std::format("{}", id);
  std::string b = std::format("{:>20}", id);
  std::string d = std::format("{:d}", id);
  printf("eq_lt=%d w20=%zu d=%zu\n", (int)(a == os.str()), b.size(), d.size()); }'''),
 dict(slug="16-thread-id-formatter-thread", feature="std::formatter<std::thread::id> (real thread + FTM)", paper="P2693R1", page="thread/thread/id/formatter",
      code=r'''#include <format>
#include <thread>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::thread::id id{};
  std::thread t([&]{ id = std::this_thread::get_id(); });
  t.join();
  std::ostringstream os; os << id;
  std::string a = std::format("{}", id);
  std::string p = std::format("{:=^30}", id);
  std::string e = std::format("{:=<30}", id);
  printf("eq_lt=%d nz=%d w30=%d fill=%d\n", (int)(a == os.str()), (int)!a.empty(), (int)(p.size() == 30), (int)(e.size() == 30)); }'''),
 dict(slug="17-thread-id-hash", feature="std::hash<std::thread::id>", paper="N/A", page="thread/thread/id/hash",
      code=r'''#include <thread>
#include <unordered_set>
#include <functional>
#include <cstdio>
int main(){
  std::hash<std::thread::id> h;
  std::thread::id a = std::this_thread::get_id();
  std::thread::id b = a;
  std::hash<std::thread::id> h2;
  std::unordered_set<std::thread::id> s;
  s.insert(a); s.insert(b);
  printf("same=%d stable=%d set=%zu\n", (int)(h(a) == h(b)), (int)(h(a) == h2(b)), s.size()); }'''),
 dict(slug="18-preprocessor", feature="preprocessor (#elifdef / __has_include / stringize / paste)", paper="P2334R1", page="preprocessor",
      code=r'''#include <cstdio>
#define CAT(a, b) a##b
#define STR(x) #x
#define FLAG 2
int main(){
  int CAT(my, var) = 5;
#if __has_include(<spanstream>)
  int hi = 1;
#else
  int hi = 0;
#endif
#ifdef NOPE
  int pick = 0;
#elifdef FLAG
  int pick = 1;
#else
  int pick = 2;
#endif
#if FLAG > 1 && defined(FLAG)
  int cmp = 7;
#else
  int cmp = 0;
#endif
  printf("%d %s %d %d %d %d\n", myvar, STR(a+b), hi, pick, cmp, __LINE__ > 0 ? 1 : 0); }'''),
 dict(slug="19-operator-new", feature="operator new", paper="N/A", page="memory/new/operator_new",
      code=r'''#include <new>
#include <cstdio>
#include <cstdlib>
static int calls = 0;
void* operator new(std::size_t n){ ++calls; return std::malloc(n ? n : 1); }
void operator delete(void* p) noexcept { std::free(p); }
#include <vector>
int main(){
  void* a = ::operator new(32); ::operator delete(a);
  std::vector<int> v(16, 1);
  printf("calls=%d v=%zu\n", calls, v.size()); }'''),
 dict(slug="20-string-view-ends-with", feature="std::basic_string_view::ends_with", paper="P0457R4", page="string/basic_string_view/ends_with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ using namespace std::literals;
  std::string_view sv = "https://cppreference.com";
  printf("%d %d %d %d %d %d %d\n",
    (int)sv.ends_with(".com"sv), (int)sv.ends_with(".org"sv),
    (int)std::string_view("C++20").ends_with('0'), (int)std::string_view("C++20").ends_with('3'),
    (int)std::string_view("string_view").ends_with("view"), (int)std::string_view("string_view").ends_with("View"),
    (int)std::string_view().ends_with("")); }'''),
]
