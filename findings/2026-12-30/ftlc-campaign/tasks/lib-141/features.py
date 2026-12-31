STD = None
FEATURES = [
 dict(slug='01-header-string-view', std='c++17', feature='<string_view> header', paper='P0220R1', page='header/string view', note='', code=r"""#include <string_view>
#include <cstdio>
int main() {
    std::string_view sv = "hello";
    std::printf("size=%d sub=%.3s\n", (int)sv.size(), sv.substr(0, 3).data());
    return 0;
}
"""),
 dict(slug='02-header-utility', std='c++17', feature='<utility> header', paper='C++11', page='header/utility', note='', code=r"""#include <utility>
#include <cstdio>
int main() {
    std::pair<int, int> p = std::make_pair(1, 2);
    int x = 3, y = 4;
    std::swap(x, y);
    std::printf("p=%d,%d x=%d y=%d\n", p.first, p.second, x, y);
    return 0;
}
"""),
 dict(slug='03-header-variant', std='c++17', feature='<variant> header', paper='P0088R3', page='header/variant', note='', code=r"""#include <variant>
#include <string>
#include <cstdio>
int main() {
    std::variant<int, std::string> v = 5;
    std::printf("idx=%d val=%d\n", v.index(), std::get<int>(v));
    v = std::string("hi");
    std::printf("idx=%d val=%s\n", v.index(), std::get<std::string>(v).c_str());
    return 0;
}
"""),
 dict(slug='04-io', std='c++17', feature='iostream basics (std::cout/cin/cerr)', paper='N3337', page='io', note='', code=r"""#include <iostream>
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream os;
    os << "n=" << 42;
    std::printf("%s\n", os.str().c_str());
    std::cout << "cout " << 7 << "\n";
    return 0;
}
"""),
 dict(slug='05-io-c-FILE', std='c++17', feature='std::FILE / fopen / fclose', paper='C++11', page='io/c/FILE', note='', code=r"""#include <cstdio>
int main() {
    std::FILE* f = std::tmpfile();
    std::fputs("abc", f);
    std::rewind(f);
    char buf[8] = {0};
    std::fread(buf, 1, 3, f);
    std::fclose(f);
    std::printf("buf=%s\n", buf);
    return 0;
}
"""),
 dict(slug='06-io-c-fpos-t', std='c++17', feature='std::fpos / std::fpos_t', paper='C++11', page='io/c/fpos t', note='', code=r"""#include <cstdio>
#include <ios>
int main() {
    std::fpos_t p;
    std::FILE* f = std::tmpfile();
    std::fputs("hello", f);
    std::fgetpos(f, &p);
    std::fsetpos(f, &p);
    int c = std::fgetc(f);
    std::fclose(f);
    std::streampos sp(0);
    std::printf("c=%c pos=%d zero=%d\n", (char)c, (int)sp, (int)(sp == std::streampos(0)));
    return 0;
}
"""),
 dict(slug='07-iterator-data', std='c++17', feature='std::data', paper='N4280', page='iterator/data', note='', code=r"""#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    int a[2] = {4, 5};
    std::printf("%d %d same=%d\n", *std::data(v), *std::data(a), (int)(std::data(a) == a));
    return 0;
}
"""),
 dict(slug='08-iterator-empty', std='c++17', feature='std::empty', paper='N4280', page='iterator/empty', note='', code=r"""#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    int a[2] = {1, 2};
    std::printf("v_empty=%d a_empty=%d\n", (int)std::empty(v), (int)std::empty(a));
    return 0;
}
"""),
 dict(slug='09-memory-c-realloc', std='c++17', feature='std::realloc', paper='C++11', page='memory/c/realloc', note='', code=r"""#include <cstdlib>
#include <cstring>
#include <cstdio>
int main() {
    int* p = (int*)std::malloc(2 * sizeof(int));
    p[0] = 1; p[1] = 2;
    p = (int*)std::realloc(p, 4 * sizeof(int));
    p[2] = 3;
    std::printf("%d %d %d\n", p[0], p[1], p[2]);
    std::free(p);
    return 0;
}
"""),
 dict(slug='10-memory-enable-shared-from-this-shared-from-this', std='c++17', feature='std::enable_shared_from_this::shared_from_this', paper='C++11', page='memory/enable shared from this/shared from this', note='', code=r"""#include <memory>
#include <cstdio>
struct S : std::enable_shared_from_this<S> { int v = 9; };
int main() {
    auto p = std::make_shared<S>();
    auto q = p->shared_from_this();
    std::printf("same=%d use=%d v=%d\n", (int)(p == q), (int)p.use_count(), q->v);
    return 0;
}
"""),
 dict(slug='11-memory-new-bad-array-new-length', std='c++17', feature='std::bad_array_new_length', paper='C++11', page='memory/new/bad array new length', note='', code=r"""#include <new>
#include <cstdio>
#include <cstring>
#include <exception>
int main() {
    try { throw std::bad_array_new_length(); }
    catch (const std::bad_alloc&) { std::printf("caught_as_bad_alloc\n"); }
    std::printf("what_nonempty=%d sizeof_ge=%d\n", (int)(strlen(std::bad_array_new_length().what()) > 0),
        (int)(sizeof(std::bad_array_new_length) >= sizeof(std::bad_alloc)));
    return 0;
}
"""),
 dict(slug='12-memory-new-nothrow-t', std='c++17', feature='std::nothrow_t / nothrow', paper='C++11', page='memory/new/nothrow t', note='', code=r"""#include <new>
#include <cstdio>
int main() {
    int* p = new (std::nothrow) int[4];
    int* q = new (std::nothrow) int(5);
    std::printf("ok=%d q=%d\n", (int)(p != nullptr), *q);
    delete[] p; delete q;
    const char* sc = "x";
    std::printf("sizeof=%d\n", (int)(sizeof(std::nothrow_t) >= 1 && sc[0] == 'x'));
    return 0;
}
"""),
 dict(slug='13-memory-raw-storage-iterator-operator', std='c++17', feature='std::raw_storage_iterator::operator*', paper='C++11', page='memory/raw storage iterator/operator*', note="ftlc: use of undeclared identifier 'raw_storage_iterator' (std::raw_storage_iterator not implemented in ftlc; same as wave-1 lib-047/17 raw-storage-iterator-deref; documented/ftlc-unsupported)", verdict_override='ftlc-unsupported', code=r"""// note: cppreference mirror page missing locally; case written from the standard signature
#include <memory>
#include <new>
#include <cstdio>
int main() {
    void* buf = ::operator new(sizeof(int) * 2);
    int* p = static_cast<int*>(buf);
    std::raw_storage_iterator<int*, int> it(p);
    *it = 7;
    ++it;
    *it = 8;
    std::printf("v=%d,%d\n", p[0], p[1]);
    ::operator delete(buf);
    return 0;
}
"""),
 dict(slug='14-memory-scoped-allocator-adaptor-operator-cmp', std='c++17', feature='std::scoped_allocator_adaptor comparison', paper='C++11', page='memory/scoped allocator adaptor/operator cmp', note='', code=r"""#include <scoped_allocator>
#include <cstdio>
int main() {
    std::scoped_allocator_adaptor<std::allocator<int>> a, b;
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != b));
    return 0;
}
"""),
 dict(slug='15-memory-shared-ptr-hash', std='c++17', feature='std::hash<std::shared_ptr>', paper='C++11', page='memory/shared ptr/hash', note='', code=r"""#include <memory>
#include <functional>
#include <cstdio>
int main() {
    auto p = std::make_shared<int>(1);
    auto q = p;
    std::hash<std::shared_ptr<int>> h;
    std::printf("same=%d\n", (int)(h(p) == h(q)));
    return 0;
}
"""),
 dict(slug='16-memory-shared-ptr-operator', std='c++17', feature='std::shared_ptr::operator*', paper='C++11', page='memory/shared ptr/operator*', note='cppreference mirror page missing; written from standard signature', code=r"""// note: cppreference mirror page missing locally; case written from the standard signature
#include <memory>
#include <cstdio>
int main() {
    auto p = std::make_shared<int>(41);
    *p += 1;
    std::printf("v=%d\n", *p);
    return 0;
}
"""),
 dict(slug='17-named-req-ContiguousContainer', std='c++17', feature='ContiguousContainer named requirement', paper='C++17', page='named req/ContiguousContainer', note='', code=r"""#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    int* p = &v[1];
    std::printf("contig=%d diff=%d\n", (int)(p + 1 == &v[2]), (int)(&v[3] - &v[0]));
    return 0;
}
"""),
 dict(slug='18-named-req-ContiguousIterator', std='c++17', feature='ContiguousIterator named requirement', paper='C++17', page='named req/ContiguousIterator', note='', code=r"""#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    auto it = v.begin();
    std::printf("deref=%d next=%d\n", *it, *(it + 2));
    return 0;
}
"""),
 dict(slug='19-named-req-RandomAccessIterator', std='c++17', feature='RandomAccessIterator named requirement', paper='C++17', page='named req/RandomAccessIterator', note='', code=r"""#include <vector>
#include <iterator>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    auto a = v.begin(), b = v.end();
    std::printf("diff=%d idx=%d cmp=%d\n", (int)(b - a), (int)(a[2]), (int)(a < b));
    return 0;
}
"""),
 dict(slug='20-named-req-SequenceContainer', std='c++17', feature='SequenceContainer named requirement', paper='C++17', page='named req/SequenceContainer', note='', code=r"""#include <vector>
#include <deque>
#include <list>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2}, d;
    d.assign(v.begin(), v.end());
    v.insert(v.begin(), 0);
    v.erase(v.begin());
    std::deque<int> q{3};
    std::list<int> l{4};
    std::printf("v=%d d=%d q=%d l=%d\n", v.front(), d.front(), q.front(), l.front());
    return 0;
}
"""),
]
