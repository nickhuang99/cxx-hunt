# -*- coding: utf-8 -*-
"""case snippets for io/* pages (lib-069..lib-074), -std=c++11 -O0."""
C = {}
M = {}


def add(page, title, why, code):
    C[page] = code.strip('\n') + '\n'
    M[page] = (title, why)


def cls_type(cls, hdr=None):
    return {'basic ofstream': 'ofstream', 'basic ifstream': 'ifstream', 'basic fstream': 'fstream',
            'basic ostringstream': 'ostringstream', 'basic istringstream': 'istringstream',
            'basic stringstream': 'stringstream', 'basic istream': 'istream',
            'basic ostream': 'ostream', 'basic iostream': 'iostream',
            'basic stringbuf': 'stringbuf', 'basic streambuf': 'streambuf',
            'basic filebuf': 'filebuf', 'basic ios': 'ios'}.get(cls, cls)


def strstream_swap(cls):
    st = cls_type(cls)
    if st == 'istringstream':
        body = """#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::istringstream a("1 2");
    std::istringstream b("3 4 5");
    a.swap(b);
    int x = 0;
    a >> x;
    std::printf("x=%%d done=%%d\\n", x, (int)(a.str().size() == 5));
    return 0;
}
"""
    elif st == 'ostringstream':
        body = """#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << "AAA";
    b << "BB";
    a.swap(b);
    std::printf("a=%%s b=%%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
"""
    else:
        body = """#include <sstream>
#include <cstdio>
int main() {
    std::stringstream a, b;
    a << "AAA";
    b << "BB";
    a.swap(b);
    std::printf("a=%%s b=%%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
"""
    add('io/%s/swap' % cls, 'std::%s::swap' % cls, 'C++11 member swap exchanges buffers/state', body)


def strstream_swap2(cls):
    st = cls_type(cls)
    if st == 'istringstream':
        body = """#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::istringstream a("1");
    std::istringstream b("2 3");
    using std::swap;
    swap(a, b);
    int x = 0;
    a >> x;
    std::printf("x=%%d sz=%%zu\\n", x, a.str().size());
    return 0;
}
"""
    else:
        body = """#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::@T@ a, b;
    a << "1";
    b << "22";
    using std::swap;
    swap(a, b);
    std::printf("a=%%s b=%%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
""".replace('@T@', st)
    add('io/%s/swap2' % cls, 'std::swap(std::%s)' % cls, 'C++11 non-member swap for %s' % st, body)


def fstream_swap(cls):
    st = cls_type(cls)
    add('io/%s/swap' % cls, 'std::%s::swap' % cls, 'C++11 member swap of file stream: rdbuf and state swap', """
#include <fstream>
#include <cstdio>
int main() {
    std::@T@ a, b;
    a.swap(b);
    std::printf("open=%%d\\n", (int)a.is_open());
    return 0;
}
""".replace('@T@', st))


def fstream_swap2(cls):
    st = cls_type(cls)
    add('io/%s/swap2' % cls, 'std::swap(std::%s)' % cls, 'C++11 non-member swap for %s' % st, """
#include <fstream>
#include <utility>
#include <cstdio>
int main() {
    std::@T@ a, b;
    using std::swap;
    swap(a, b);
    std::printf("ok=%%d\\n", (int)(!a.is_open() && !b.is_open()));
    return 0;
}
""".replace('@T@', st))


def fstream_assign(cls):
    st = cls_type(cls)
    if st == 'ofstream':
        body = """#include <fstream>
#include <cstdio>
int main() {
    std::ofstream a("fw_ofs_assign.txt", std::ios::out);
    a << "data";
    std::ofstream b;
    b = std::move(a);
    std::printf("open=%d fail=%d\\n", (int)b.is_open(), (int)b.fail());
    b.close();
    return 0;
}
"""
    elif st == 'ifstream':
        body = """#include <fstream>
#include <cstdio>
int main() {
    { std::ofstream o("fw_ifs_assign.txt"); o << "xyz"; }
    std::ifstream a("fw_ifs_assign.txt");
    std::ifstream b;
    b = std::move(a);
    int c = b.get();
    std::printf("open=%d c=%d\\n", (int)b.is_open(), c);
    b.close();
    return 0;
}
"""
    else:
        body = """#include <fstream>
#include <cstdio>
int main() {
    std::fstream a("fw_fs_assign.txt", std::ios::in | std::ios::out | std::ios::trunc);
    a << "data";
    a.seekg(0);
    std::fstream b;
    b = std::move(a);
    int c = b.get();
    std::printf("open=%d c=%d\\n", (int)b.is_open(), c);
    b.close();
    return 0;
}
"""
    add('io/%s/operator=' % cls, 'std::%s::operator=' % cls, 'C++11 move assignment of %s stream (source becomes disowned)' % st, body)


# ---------------- string streams ----------------
strstream_swap('basic ostringstream'); strstream_swap2('basic ostringstream')
strstream_swap('basic istringstream'); strstream_swap2('basic istringstream')
strstream_swap('basic stringstream'); strstream_swap2('basic stringstream')

add('io/basic ostringstream/operator=', 'std::basic_ostringstream::operator=', 'C++11 move assignment of ostringstream carries the string', '''
#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::ostringstream a;
    a << "val=" << 42;
    std::ostringstream b;
    b = std::move(a);
    std::printf("%s\\n", b.str().c_str());
    return 0;
}
''')

add('io/basic istringstream/operator=', 'std::basic_istringstream::operator=', 'C++11 move assignment of istringstream carries the read position', '''
#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::istringstream a("10 20 30");
    int x = 0;
    a >> x;
    std::istringstream b;
    b = std::move(a);
    int y = 0;
    b >> y;
    std::printf("x=%d y=%d\\n", x, y);
    return 0;
}
''')

add('io/basic stringstream/operator=', 'std::basic_stringstream::operator=', 'C++11 move assignment of stringstream', '''
#include <sstream>
#include <cstdio>
int main() {
    std::stringstream a;
    a << "55";
    std::stringstream b;
    b = std::move(a);
    int v = 0;
    b >> v;
    std::printf("v=%d\\n", v);
    return 0;
}
''')

add('io/basic ostringstream/swap', 'std::basic_ostringstream::swap', 'C++11 member swap', '''
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << "ab";
    b << "cd";
    a.swap(b);
    std::printf("a=%s b=%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
''')

add('io/basic ofstream/operator=', 'std::basic_ofstream::operator=', 'C++11 move assignment of ofstream', '''
#include <fstream>
#include <cstdio>
int main() {
    std::ofstream a("fw_ofs_tmp.txt");
    a << "x";
    std::ofstream b;
    b = std::move(a);
    std::printf("open=%d\\n", (int)b.is_open());
    b.close();
    return 0;
}
''')

for cls in ('basic ofstream', 'basic ifstream', 'basic fstream'):
    fstream_swap(cls); fstream_swap2(cls); fstream_assign(cls)

add('io/basic ofstream/basic ofstream', 'std::basic_ofstream::basic_ofstream', 'C++11 constructors: default, filename+openmode, move constructor', '''
#include <fstream>
#include <cstdio>
int main() {
    std::ofstream a;
    std::ofstream b("fw_ofs_ctor.txt", std::ios::out | std::ios::trunc);
    b << "hi";
    b.close();
    std::ofstream c(std::move(b));
    std::printf("open=%d moved=%d\\n", (int)c.is_open(), (int)b.is_open());
    return 0;
}
''')

add('io/basic ofstream/close', 'std::basic_ofstream::close', 'closes the file; failbit set on failure', '''
#include <fstream>
#include <cstdio>
int main() {
    std::ofstream f("fw_ofs_close.txt");
    f << "data";
    f.close();
    std::printf("open=%d fail=%d\\n", (int)f.is_open(), (int)f.fail());
    return 0;
}
''')

add('io/basic ifstream/basic ifstream', 'std::basic_ifstream::basic_ifstream', 'C++11 constructors: default, filename, move', '''
#include <fstream>
#include <cstdio>
int main() {
    {
        std::ofstream o("fw_ifs_ctor.txt");
        o << "abc";
    }
    std::ifstream a("fw_ifs_ctor.txt");
    std::ifstream b(std::move(a));
    std::printf("open=%d moved=%d\\n", (int)b.is_open(), (int)a.is_open());
    return 0;
}
''')

add('io/basic ifstream/close', 'std::basic_ifstream::close', 'closes the input file', '''
#include <fstream>
#include <cstdio>
int main() {
    {
        std::ofstream o("fw_ifs_close.txt");
        o << "z";
    }
    std::ifstream f("fw_ifs_close.txt");
    int c = f.get();
    f.close();
    std::printf("c=%d open=%d\\n", c, (int)f.is_open());
    return 0;
}
''')

add('io/basic fstream/basic fstream', 'std::basic_fstream::basic_fstream', 'C++11 constructors: default, filename+mode (in|out), move', '''
#include <fstream>
#include <cstdio>
int main() {
    std::fstream a("fw_fs_ctor.txt", std::ios::in | std::ios::out | std::ios::trunc);
    a << "xy";
    a.seekg(0);
    int c = a.get();
    std::fstream b(std::move(a));
    std::printf("c=%d open=%d\\n", c, (int)b.is_open());
    return 0;
}
''')

add('io/basic fstream/close', 'std::basic_fstream::close', 'closes the file stream', '''
#include <fstream>
#include <cstdio>
int main() {
    std::fstream f("fw_fs_close.txt", std::ios::out);
    f << "1";
    f.close();
    std::printf("open=%d\\n", (int)f.is_open());
    return 0;
}
''')

add('io/basic fstream/operator=', 'std::basic_fstream::operator=', 'C++11 move assignment of fstream', '''
#include <fstream>
#include <cstdio>
int main() {
    std::fstream a("fw_fs_assign.txt", std::ios::out);
    a << "q";
    std::fstream b;
    b = std::move(a);
    std::printf("open=%d\\n", (int)b.is_open());
    b.close();
    return 0;
}
''')

add('io/basic istream/operator=', 'std::basic_istream::operator=', 'C++11 protected move assignment: move assign through a derived streambuf-owning stream (istringstream)', '''
#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void assign(std::istream&& o) { static_cast<std::istream&>(*this).operator=(std::move(o)); }
};
int main() {
    std::stringstream a;
    a << "12";
    D d;
    d.assign(std::move(static_cast<std::istream&>(a)));
    std::printf("ok=%d\\n", (int)d.good());
    return 0;
}
''')

add('io/basic istream/swap', 'std::basic_istream::swap', 'C++11 protected swap of basic_istream state (via derived)', '''
#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void do_swap(std::istream& o) { swap(o); }
};
int main() {
    std::istringstream a("1 2");
    std::istringstream b("3");
    D d;
    d.do_swap(static_cast<std::istream&>(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
''')

add('io/basic istream/~basic istream', 'std::basic_istream::~basic_istream', 'destructor does not destroy an unowned streambuf; istringstream destroys its buffer', '''
#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    ~D() { std::printf("dtor\\n"); }
};
int main() {
    std::printf("start\\n");
    { std::istringstream s("x"); }
    std::printf("end\\n");
    return 0;
}
''')

add('io/basic istream/sync', 'std::basic_istream::sync', 'sync() calls rdbuf()->pubsync(); returns 0 on success (stringbuf)', '''
#include <sstream>
#include <cstdio>
int main() {
    std::istringstream s("abc");
    int r = s.sync();
    std::printf("r=%d\\n", r);
    return 0;
}
''')

add('io/basic ostream/~basic ostream', 'std::basic_ostream::~basic_ostream', 'destructor; sentry-like output still flushed', '''
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << "x";
    std::printf("before=%s\\n", s.str().c_str());
    return 0;
}
''')

add('io/basic ostream/flush', 'std::basic_ostream::flush', 'flush() empties the buffer into the sink; returns *this', '''
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << "abc";
    std::ostream& r = s.flush();
    std::printf("same=%d str=%s\\n", (int)(&r == &s), s.str().c_str());
    return 0;
}
''')

add('io/basic iostream/operator=', 'std::basic_iostream::operator=', 'C++11 protected move assignment of basic_iostream via stringstream derived', '''
#include <sstream>
#include <cstdio>
struct D : std::iostream {
    D() : std::iostream(0) {}
    void assign(std::iostream&& o) { static_cast<std::iostream&>(*this).operator=(std::move(o)); }
};
int main() {
    std::stringstream a;
    a << "12";
    D d;
    d.assign(std::move(static_cast<std::iostream&>(a)));
    std::printf("ok=%d\\n", (int)d.good());
    return 0;
}
''')

add('io/basic iostream/swap', 'std::basic_iostream::swap', 'C++11 protected swap of basic_iostream state via stringstream', '''
#include <sstream>
#include <cstdio>
struct D : std::iostream {
    D() : std::iostream(0) {}
    void do_swap(std::iostream& o) { swap(o); }
};
int main() {
    std::stringstream a, b;
    a << "1";
    D d;
    d.do_swap(static_cast<std::iostream&>(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
''')

add('io/basic ios/move', 'std::basic_ios::move', 'C++11 protected move(ios&): copies all state except rdbuf', '''
#include <sstream>
#include <cstdio>
struct D : std::ios {
    D() : std::ios(0) {}
    void do_move(std::ios& other) { move(other); }
};
int main() {
    std::stringstream a;
    a.setstate(std::ios::eofbit);
    D d;
    d.do_move(a);
    std::printf("d_eof=%d\n", (int)d.eof());
    return 0;
}
''')

add('io/basic ios/swap', 'std::basic_ios::swap', 'C++11 protected swap of all state except rdbuf', '''
#include <sstream>
#include <cstdio>
struct D : std::ios {
    D() : std::ios(0) {}
    void do_swap(std::ios& other) { swap(other); }
};
int main() {
    std::stringstream a;
    a.setstate(std::ios::failbit);
    D d;
    d.do_swap(a);
    std::printf("d_fail=%d\n", (int)d.fail());
    return 0;
}
''')

add('io/basic ios/set rdbuf', 'std::basic_ios::set_rdbuf', 'C++11 protected set_rdbuf: attaches a buffer without clearing state', '''
#include <sstream>
#include <cstdio>
struct S : std::ostringstream {
    void attach(std::streambuf* p) { set_rdbuf(p); }
};
int main() {
    std::ostringstream src;
    src << "hey";
    S a;
    a.attach(src.rdbuf());
    std::printf("state=%d\\n", (int)a.good());
    return 0;
}
''')

add('io/basic ios/init', 'std::basic_ios::init', 'C++11 protected init: initializes state from a streambuf (called by derived ctors)', '''
#include <sstream>
#include <cstdio>
struct I : std::ios {
    I(std::streambuf* b) { init(b); }
};
int main() {
    std::stringbuf sb("abc");
    I x(&sb);
    std::printf("good=%d rdbuf=%d\\n", (int)x.good(), (int)(x.rdbuf() == &sb));
    return 0;
}
''')

add('io/basic streambuf/basic streambuf', 'std::basic_streambuf::basic_streambuf', 'C++11 protected ctor and copy/move assignment of streambuf', '''
#include <streambuf>
#include <cstdio>
struct B : std::streambuf {
    B() {}
    void setup(char* lo, char* hi) { setp(lo, hi); }
    int gptr_null() { return (int)(this->gptr() == 0); }
    int pptr_eq(char* p) { return (int)(pptr() == p); }
};
int main() {
    B b;
    char buf[8];
    b.setup(buf, buf + 8);
    std::printf("pptr=%d gptrnull=%d\n", b.pptr_eq(buf), b.gptr_null());
    return 0;
}
''')

add('io/basic filebuf/~basic filebuf', 'std::basic_filebuf::~basic_filebuf', 'destructor closes the file if open', '''
#include <fstream>
#include <cstdio>
int main() {
    std::filebuf fb;
    fb.open("fw_fb_dtor.txt", std::ios::out);
    fb.sputn("abc", 3);
    std::printf("open=%d\\n", (int)fb.is_open());
    return 0;
}
''')

add('io/basic filebuf/imbue', 'std::basic_filebuf::imbue', 'C++11 imbue of filebuf; returns previous locale; codecvt state reset', '''
#include <fstream>
#include <locale>
#include <cstdio>
struct F : std::filebuf {
    void do_imbue(const std::locale& l) { imbue(l); }
};
int main() {
    F fb;
    fb.open("fw_fb_imbue.txt", std::ios::out);
    fb.do_imbue(std::locale::classic());
    std::printf("name=%s\\n", fb.getloc().name().c_str());
    return 0;
}
''')

add('io/basic stringbuf/basic stringbuf', 'std::basic_stringbuf::basic_stringbuf', 'C++11 constructors: default, (ios_base::openmode), (const string&, mode)', '''
#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::stringbuf a;
    std::stringbuf b(std::ios::out);
    std::stringbuf c(std::string("abc"), std::ios::in | std::ios::out);
    int ch = c.sgetc();
    c.sputc('x');
    std::printf("ch=%d c=%s\\n", ch, c.str().c_str());
    return 0;
}
''')

add('io/basic stringbuf/operator=', 'std::basic_stringbuf::operator=', 'C++11 move assignment of stringbuf carries the string and openmode', '''
#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf a(std::ios::out);
    a.sputn("123", 3);
    std::stringbuf b;
    b = std::move(a);
    std::string s = b.str();
    std::printf("s=%s\\n", s.c_str());
    return 0;
}
''')

add('io/basic stringbuf/swap', 'std::basic_stringbuf::swap', 'C++11 member swap', '''
#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf a(std::string("ab"), std::ios::in);
    std::stringbuf b(std::string("cd"), std::ios::in);
    a.swap(b);
    std::printf("a=%s b=%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
''')

add('io/basic stringbuf/swap2', 'std::swap(std::basic_stringbuf)', 'C++11 non-member swap', '''
#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::stringbuf a(std::string("1"), std::ios::in);
    std::stringbuf b(std::string("22"), std::ios::in);
    using std::swap;
    swap(a, b);
    std::printf("a=%s b=%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
''')

add('io/basic stringbuf/seekpos', 'std::basic_stringbuf::seekpos', 'C++11 protected seekpos: repositions get/put pointer to an absolute position', '''
#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf sb(std::string("hello"), std::ios::in | std::ios::out);
    typedef std::char_traits<char> T;
    std::streampos r = sb.pubseekpos(2, std::ios::in);
    int c = sb.sgetc();
    std::printf("r=%ld c=%d\\n", (long)r, c);
    return 0;
}
''')

add('io/basic stringbuf/swap', 'std::basic_stringbuf::swap', 'member swap', '''
#include <sstream>
#include <cstdio>
int main() { std::stringbuf a; std::stringbuf b; a.swap(b); std::printf("ok\\n"); return 0; }
''')

add('io/basic istringstream/view', 'std::basic_istringstream::view', 'C++20 view() of the underlying string (since C++20, P0408R7); under -std=c++11 must not exist', '''
#include <sstream>
#include <string>
#include <string_view>
#include <cstdio>
int main() {
    std::istringstream s("abc");
    std::string_view v = s.view();
    std::printf("v=%s\\n", std::string(v.data(), v.size()).c_str());
    return 0;
}
''')

add('io/basic stringstream/view', 'std::basic_stringstream::view', 'C++20 view() accessor; under -std=c++11 must not exist', '''
#include <sstream>
#include <string_view>
#include <cstdio>
int main() {
    std::stringstream s;
    s << "xy";
    std::string_view v = s.view();
    std::printf("v=%.*s\\n", (int)v.size(), v.data());
    return 0;
}
''')

add('io/fpos', 'std::fpos', 'C++11 stream position type: converting to streamoff, arithmetic, comparison, state()', '''
#include <ios>
#include <cstdio>
int main() {
    std::streampos p(10);
    std::streamoff o = p;
    std::streampos q = p + std::streamoff(5);
    std::printf("o=%ld q=%ld eq=%d\\n", (long)o, (long)q, (int)(q == std::streampos(15)));
    return 0;
}
''')

add('io/c/fscanf', 'std::scanf / std::fscanf / std::sscanf', 'C++11 C-style formatted input wrappers; sscanf return value', '''
#include <cstdio>
int main() {
    int a = 0, b = 0;
    char s[8] = {0};
    int r = std::sscanf("12 34 hi", "%d %d %7s", &a, &b, s);
    std::printf("r=%d a=%d b=%d s=%s\\n", r, a, b, s);
    return 0;
}
''')

add('io/c/fwscanf', 'std::wscanf / std::fwscanf / std::swscanf', 'C++11 wide C-style formatted input', '''
#include <cwchar>
#include <cstdio>
int main() {
    int a = 0;
    double d = 0;
    int r = std::swscanf(L"7 2.5", L"%d %lf", &a, &d);
    std::printf("r=%d a=%d d=%.1f\\n", r, a, d);
    return 0;
}
''')

add('io/c/vfscanf', 'std::vscanf / std::vfscanf / std::vsscanf', 'C++11 va_list formatted input family', '''
#include <cstdarg>
#include <cstdio>
static int do_scan(const char* s, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    int v = 0; char c = 0;
    int r = do_scan("42 x", "%d %c", &v, &c);
    std::printf("r=%d v=%d c=%c\\n", r, v, c);
    return 0;
}
''')

add('io/c/vfwscanf', 'std::vwscanf / std::vfwscanf / std::vswscanf', 'C++11 wide va_list formatted input', '''
#include <cstdarg>
#include <cwchar>
#include <cstdio>
static int do_scan(const wchar_t* s, const wchar_t* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vswscanf(s, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    int v = 0;
    int r = do_scan(L"9", L"%d", &v);
    std::printf("r=%d v=%d\\n", r, v);
    return 0;
}
''')

add('io/c/vfprintf', 'std::vprintf / std::vfprintf / std::vsprintf / std::vsnprintf', 'C++11 vsnprintf: bounded output and return length', '''
#include <cstdarg>
#include <cstdio>
static int show(char* buf, std::size_t n, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vsnprintf(buf, n, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    char buf[8];
    int r = show(buf, sizeof buf, "%d-%s", 12, "abcd");
    std::printf("r=%d buf=%s\\n", r, buf);
    return 0;
}
''')

add('io/io errc/make error code', 'std::make_error_code(std::io_errc)', 'C++11 io_errc -> error_code', '''
#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::io_errc::stream);
    std::printf("val=%d cat=%s msg=%s\\n", ec.value(), ec.category().name(), ec.message().c_str());
    return 0;
}
''')

add('io/io errc/make error condition', 'std::make_error_condition(std::io_errc)', 'C++11 io_errc -> error_condition', '''
#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::io_errc::stream);
    std::printf("val=%d eq=%d\\n", ec.value(), (int)(ec == std::make_error_code(std::io_errc::stream)));
    return 0;
}
''')

add('io/io errc/is error code enum', 'std::is_error_code_enum<std::io_errc>', 'C++11 trait specialization true for io_errc', '''
#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::io_errc::stream;   // implicit via is_error_code_enum
    std::printf("t=%d ec=%d\\n", (int)std::is_error_code_enum<std::io_errc>::value, ec.value());
    return 0;
}
''')

add('io/manip/setiosflags', 'std::setiosflags', 'C++11 manipulator sets format flags and returns to stream', '''
#include <sstream>
#include <iomanip>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << std::setiosflags(std::ios::hex | std::ios::showbase) << 255;
    std::printf("s=%s\\n", s.str().c_str());
    return 0;
}
''')

add('io/manip/setprecision', 'std::setprecision', 'C++11 setprecision for fixed and default float formatting', '''
#include <sstream>
#include <iomanip>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << std::setprecision(3) << 3.14159;
    b << std::fixed << std::setprecision(2) << 3.14159;
    std::printf("a=%s b=%s\\n", a.str().c_str(), b.str().c_str());
    return 0;
}
''')

add('string/wide/wcstoul', 'std::wcstoul / std::wcstoull', 'C++11 wide string to unsigned long conversion, base prefix and endptr', '''
#include <cwchar>
#include <cstdio>
int main() {
    wchar_t* end = 0;
    unsigned long a = std::wcstoul(L"0x1f rest", &end, 0);
    unsigned long long b = std::wcstoull(L"18446744073709551615", 0, 10);
    std::printf("a=%lu rest=%ls b=%llu\\n", a, end, b);
    return 0;
}
''')

add('string/byte/strtoul', 'std::strtoul / std::strtoull', 'C++11 byte string to unsigned long: base 0 prefix, endptr, errno ERANGE', '''
#include <cstdlib>
#include <cerrno>
#include <cstdio>
int main() {
    char* end = 0;
    unsigned long a = std::strtoul("  077 tail", &end, 0);
    errno = 0;
    unsigned long b = std::strtoul("99999999999999999999999", 0, 10);
    std::printf("a=%lu rest=%s range=%d b=%lu\\n", a, end, (int)(errno == ERANGE), b);
    return 0;
}
''')

add('string/basic string/to string', 'std::to_string', 'C++11 to_string overloads (int, long, unsigned, float, double)', '''
#include <string>
#include <cstdio>
int main() {
    std::string a = std::to_string(-42);
    std::string b = std::to_string(3.5);
    std::string c = std::to_string(255u);
    std::printf("a=%s b=%s c=%s\\n", a.c_str(), b.c_str(), c.c_str());
    return 0;
}
''')

add('string/basic string/to wstring', 'std::to_wstring', 'C++11 to_wstring overloads', '''
#include <string>
#include <cwchar>
#include <cstdio>
int main() {
    std::wstring a = std::to_wstring(42);
    std::wstring b = std::to_wstring(-1.5);
    std::wprintf(L"a=%ls b=%ls\\n", a.c_str(), b.c_str());
    return 0;
}
''')
