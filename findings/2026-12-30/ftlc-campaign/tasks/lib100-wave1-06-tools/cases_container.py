# -*- coding: utf-8 -*-
"""case snippets for container / iterator pages (lib-064..lib-069), -std=c++11 -O0."""
C = {}
M = {}


def add(page, title, why, code):
    C[page] = code.strip('\n') + '\n'
    M[page] = (title, why)


add('container/vector/rend', 'std::vector::rend / crend', 'C++11 reverse iteration: rbegin..rend, const overload crend', '''
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.push_back(1); v.push_back(2); v.push_back(3);
    int sum = 0;
    for (std::vector<int>::reverse_iterator it = v.rbegin(); it != v.rend(); ++it) sum = sum * 10 + *it;
    const std::vector<int>& cv = v;
    std::vector<int>::const_reverse_iterator cit = cv.crend();
    --cit;
    std::vector<int>::difference_type d = cv.rend() - cv.rbegin();
    std::printf("sum=%d first=%d d=%ld back=%d\\n", sum, *cit, (long)d, *v.rbegin());
    return 0;
}
''')

add('container/vector/emplace', 'std::vector::emplace', 'in-place construct at a position; returns iterator to the new element', '''
#include <vector>
#include <string>
#include <cstdio>
struct P { int a; std::string s; P(int x, const char* t) : a(x), s(t) {} };
int main() {
    std::vector<P> v;
    v.reserve(4);
    v.emplace_back(1, "one");
    std::vector<P>::iterator it = v.emplace(v.begin(), 0, "zero");
    int ra = it->a;
    v.emplace(v.end(), 2, "two");
    std::printf("sz=%zu first=%d:%s retA=%d last=%d:%s\\n", v.size(), v[0].a, v[0].s.c_str(),
                ra, v[2].a, v[2].s.c_str());
    return 0;
}
''')

add('container/vector/emplace back', 'std::vector::emplace_back', 'emplace_back constructs in place; in C++11 its return type is void (reference only since C++17)', '''
#include <vector>
#include <string>
#include <cstdio>
struct S { std::string s; S(int n, char c) : s((size_t)n, c) {} };
int main() {
    std::vector<S> v;
    for (int i = 0; i < 5; ++i) v.emplace_back(i, (char)('a' + i));
    v.emplace_back(3, 'z');
    std::printf("sz=%zu last=%s mid=%zu\\n", v.size(), v.back().s.c_str(), v[3].s.size());
    return 0;
}
''')

def q_adaptor(cname, hdr='queue', elem='int'):
    return None

add('container/queue/emplace', 'std::queue::emplace', 'C++11 emplace on an adaptor: constructs in place at the back, returns void', '''
#include <queue>
#include <string>
#include <cstdio>
struct T { int a; std::string b; T(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::queue<T> q;
    q.emplace(1, "one");
    q.emplace(2, "two");
    std::printf("sz=%zu f=%d:%s b=%d:%s\\n", q.size(), q.front().a, q.front().b.c_str(),
                q.back().a, q.back().b.c_str());
    return 0;
}
''')

add('container/queue/swap', 'std::queue::swap', 'member swap exchanges containers and sizes in O(1)', '''
#include <queue>
#include <deque>
#include <cstdio>
int main() {
    std::queue<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.front(), b.size(), b.front());
    return 0;
}
''')

add('container/queue/swap2', 'std::swap(std::queue)', 'non-member swap (C++11) exchanges contents; found by ADL', '''
#include <queue>
#include <utility>
#include <cstdio>
int main() {
    std::queue<int> a, b;
    a.push(1); a.push(2);
    b.push(7);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.front(), b.size(), b.front());
    return 0;
}
''')

add('container/queue/uses allocator', 'std::uses_allocator<std::queue>', 'C++11 adaptor uses_allocator: true_type when the underlying container uses that allocator', '''
#include <queue>
#include <deque>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::queue<int, std::deque<int, std::allocator<int> > >,
                                std::allocator<int> >::value;
    bool f = std::uses_allocator<std::queue<int>, int>::value;
    std::queue<int> q((std::allocator<int>()));
    q.push(1);
    std::printf("t=%d f=%d sz=%zu\\n", (int)t, (int)f, q.size());
    return 0;
}
''')

add('container/list/begin', 'std::list::begin / cbegin', 'iterator + const iterator overloads, mutating through begin', '''
#include <list>
#include <type_traits>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    const std::list<int>& cl = l;
    std::list<int>::const_iterator cb = cl.begin();
    std::list<int>::iterator b = l.begin();
    bool same = std::is_same<std::list<int>::const_iterator, decltype(cl.begin())>::value;
    int d = 0;
    for (std::list<int>::iterator it = b; it != l.end(); ++it) ++d;
    *b = 7;
    std::printf("d=%d first=%d cfirst=%d same=%d\\n", d, l.front(), *cb, (int)same);
    return 0;
}
''')

add('container/list/end', 'std::list::end / cend', 'past-the-end iterator; end()==cend() on a const list, empty list begin==end', '''
#include <list>
#include <type_traits>
#include <cstdio>
int main() {
    std::list<int> l;
    const std::list<int>& cl = l;
    bool e = (l.begin() == l.end()) && (cl.begin() == cl.end());
    l.push_back(5);
    int d = (int)std::distance(l.begin(), l.end());
    bool same = std::is_same<decltype(l.cend()), std::list<int>::const_iterator>::value;
    std::printf("empty_eq=%d d=%d same=%d\\n", (int)e, d, (int)same);
    return 0;
}
''')

add('container/list/rbegin', 'std::list::rbegin / crbegin', 'reverse iterator from the back element', '''
#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    std::list<int>::reverse_iterator r = l.rbegin();
    int first = *r;
    ++r;
    int second = *r;
    const std::list<int>& cl = l;
    std::list<int>::const_reverse_iterator cr = cl.crbegin();
    std::printf("first=%d second=%d cr=%d\\n", first, second, *cr);
    return 0;
}
''')

add('container/list/rend', 'std::list::rend / crend', 'reverse past-the-end; full reverse traversal', '''
#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    int s = 0;
    for (std::list<int>::reverse_iterator it = l.rbegin(); it != l.rend(); ++it) s = s * 10 + *it;
    const std::list<int>& cl = l;
    std::printf("s=%d d=%ld\\n", s, (long)std::distance(cl.rbegin(), cl.rend()));
    return 0;
}
''')

add('container/list/emplace', 'std::list::emplace', 'in-place construction before pos; returns iterator; list iterators stay valid', '''
#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_back(1, "one");
    std::list<P>::iterator keep = l.begin();
    std::list<P>::iterator it = l.emplace(keep, 0, "zero");
    l.emplace(l.end(), 2, "two");
    std::printf("ret=%d:%s keep=%d:%s sz=%zu\\n", it->a, it->b.c_str(), keep->a, keep->b.c_str(), l.size());
    return 0;
}
''')

add('container/list/emplace front', 'std::list::emplace_front', 'C++11 emplace at the front (returns void), O(1)', '''
#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_front(1, "a");
    l.emplace_front(2, "b");
    std::printf("sz=%zu first=%d:%s\\n", l.size(), l.front().a, l.front().b.c_str());
    return 0;
}
''')

add('container/list/emplace back', 'std::list::emplace_back', 'C++11 emplace at the back (returns void), O(1)', '''
#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_back(1, "a");
    l.emplace_back(2, "b");
    std::printf("sz=%zu back=%d:%s\\n", l.size(), l.back().a, l.back().b.c_str());
    return 0;
}
''')

add('container/deque', 'std::deque (class page)', 'C++11 deque: push_back/push_front/insert/erase at both ends, operator[], at(), range-for, allocator', '''
#include <deque>
#include <stdexcept>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(2); d.push_front(1); d.push_back(3);
    d.insert(d.begin() + 1, 9);
    int out_of_range = 0;
    try { d.at(100); } catch (const std::out_of_range&) { out_of_range = 1; }
    std::printf("sz=%zu a0=%d a1=%d back=%d oor=%d cap=%d\\n", d.size(), d[0], d[1], d.back(),
                out_of_range, (int)(d.max_size() > 0));
    return 0;
}
''')

add('container/forward list/swap2', 'std::swap(std::forward_list)', 'C++11 non-member swap of forward_list', '''
#include <forward_list>
#include <utility>
#include <cstdio>
int main() {
    std::forward_list<int> a, b;
    a.push_front(1); a.push_front(2);
    b.push_front(9);
    using std::swap;
    swap(a, b);
    int sa = 0, sb = 0;
    for (int x : a) ++sa;
    for (int x : b) ++sb;
    std::printf("a=%d/%d b=%d/%d\\n", sa, a.front(), sb, b.front());
    return 0;
}
''')

def map_like(container, hdr):
    add('container/%s/begin' % container, 'std::%s::begin' % container,
        'begin()/cbegin(): key-ordered traversal, const overload', """
#include <@H@>
#include <type_traits>
#include <cstdio>
int main() {
    std::@C@<int, int> m;
    m.insert(std::make_pair(3, 30)); m.insert(std::make_pair(1, 10)); m.insert(std::make_pair(2, 20));
    const std::@C@<int, int>& cm = m;
    std::@C@<int, int>::const_iterator cb = cm.begin();
    bool same = std::is_same<decltype(cm.begin()), std::@C@<int, int>::const_iterator>::value;
    int first = m.begin()->first;
    m.begin()->second = 11;
    std::printf("first=%%d cfirst=%%d cval=%%d same=%%d\\n", first, cb->first, cb->second, (int)same);
    return 0;
}
""".replace('@C@', container).replace('@H@', hdr))

    add('container/%s/end' % container, 'std::%s::end' % container,
        'past-the-end; empty vs non-empty; reverse-consistent distance', """
#include <@H@>
#include <iterator>
#include <cstdio>
int main() {
    std::@C@<int, int> m;
    bool e = m.begin() == m.end();
    m.insert(std::make_pair(1, 2));
    int d = (int)std::distance(m.begin(), m.end());
    const std::@C@<int, int>& cm = m;
    std::printf("empty=%%d d=%%d end_same=%%d\\n", (int)e, d, (int)(m.end() == cm.end()));
    return 0;
}
""".replace('@C@', container).replace('@H@', hdr))

    add('container/%s/rbegin' % container, 'std::%s::rbegin' % container,
        'reverse iterator starting at the largest key', """
#include <@H@>
#include <cstdio>
int main() {
    std::@C@<int, int> m;
    m.insert(std::make_pair(1, 10)); m.insert(std::make_pair(3, 30)); m.insert(std::make_pair(2, 20));
    std::@C@<int, int>::reverse_iterator r = m.rbegin();
    int k1 = r->first;
    ++r;
    int k2 = r->first;
    const std::@C@<int, int>& cm = m;
    std::printf("k1=%%d k2=%%d cr=%%d\\n", k1, k2, cm.rbegin()->first);
    return 0;
}
""".replace('@C@', container).replace('@H@', hdr))

    add('container/%s/rend' % container, 'std::%s::rend' % container,
        'reverse past-the-end; reverse traversal collects keys in descending order', """
#include <@H@>
#include <cstdio>
int main() {
    std::@C@<int, int> m;
    m.insert(std::make_pair(1, 0)); m.insert(std::make_pair(2, 0)); m.insert(std::make_pair(3, 0));
    int code = 0;
    for (std::@C@<int, int>::reverse_iterator it = m.rbegin(); it != m.rend(); ++it) code = code * 10 + it->first;
    std::printf("code=%%d\\n", code);
    return 0;
}
""".replace('@C@', container).replace('@H@', hdr))

map_like('map', 'map')
map_like('multimap', 'map')

add('container/map/emplace', 'std::map::emplace', 'C++11 emplace: duplicate key does not construct/insert; returns pair<iterator,bool>', '''
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<std::string, int> m;
    std::pair<std::map<std::string, int>::iterator, bool> r1 = m.emplace("a", 1);
    std::pair<std::map<std::string, int>::iterator, bool> r2 = m.emplace("a", 2);
    std::pair<std::map<std::string, int>::iterator, bool> r3 = m.emplace(std::piecewise_construct,
        std::forward_as_tuple("b"), std::forward_as_tuple(3));
    std::printf("ins=%d dup=%d val=%d key=%s sz=%zu r3=%d\\n", (int)r1.second, (int)r2.second,
                r2.first->second, r3.first->first.c_str(), m.size(), (int)r3.second);
    return 0;
}
''')

add('container/map/emplace hint', 'std::map::emplace_hint', 'C++11 emplace_hint returns iterator to the (possibly existing) element', '''
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<int, std::string> m;
    std::map<int, std::string>::iterator h = m.end();
    std::map<int, std::string>::iterator it = m.emplace_hint(h, 2, "two");
    it = m.emplace_hint(it, 3, "three");
    std::map<int, std::string>::iterator dup = m.emplace_hint(m.begin(), 3, "dup");
    std::printf("sz=%zu it=%d:%s dup=%s\\n", m.size(), it->first, it->second.c_str(), dup->second.c_str());
    return 0;
}
''')

add('container/multimap/emplace', 'std::multimap::emplace', 'C++11 emplace on multimap always inserts (duplicate keys allowed)', '''
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::multimap<int, std::string> m;
    m.emplace(1, "a");
    m.emplace(1, "b");
    std::map<int, std::string>::iterator it = m.emplace(1, "c");
    std::printf("sz=%zu eq=%d ret=%s\\n", m.size(), (int)m.count(1), it->second.c_str());
    return 0;
}
''')

def pq():
    add('container/priority queue/emplace', 'std::priority_queue::emplace', 'C++11 emplace with comparator: heap order preserved', '''
#include <queue>
#include <vector>
#include <string>
#include <cstdio>
struct Item { int pri; std::string name; Item(int p, const char* n) : pri(p), name(n) {} };
struct Cmp { bool operator()(const Item& a, const Item& b) const { return a.pri < b.pri; } };
int main() {
    std::priority_queue<Item, std::vector<Item>, Cmp> q;
    q.emplace(1, "low");
    q.emplace(3, "high");
    q.emplace(2, "mid");
    std::printf("sz=%zu top=%d:%s\\n", q.size(), q.top().pri, q.top().name.c_str());
    return 0;
}
''')
    add('container/priority queue/swap', 'std::priority_queue::swap', 'member swap exchanges heaps', '''
#include <queue>
#include <vector>
#include <cstdio>
int main() {
    std::priority_queue<int> a, b;
    a.push(1); a.push(5);
    b.push(9);
    a.swap(b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
''')
    add('container/priority queue/swap2', 'std::swap(std::priority_queue)', 'non-member swap (C++11)', '''
#include <queue>
#include <utility>
#include <cstdio>
int main() {
    std::priority_queue<int> a, b;
    a.push(4);
    b.push(2); b.push(8);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
''')
    add('container/priority queue/uses allocator', 'std::uses_allocator<std::priority_queue>', 'C++11 uses_allocator trait for priority_queue', '''
#include <queue>
#include <vector>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::priority_queue<int, std::vector<int>, std::less<int> >,
                                std::allocator<int> >::value;
    bool f = std::uses_allocator<std::priority_queue<int>, int>::value;
    std::printf("t=%d f=%d\\n", (int)t, (int)f);
    return 0;
}
''')
    add('container/priority queue/pop', 'std::priority_queue::pop', 'removes the top (largest) element; size shrinks', '''
#include <queue>
#include <cstdio>
int main() {
    std::priority_queue<int> q;
    q.push(3); q.push(1); q.push(4);
    int a = q.top();
    q.pop();
    int b = q.top();
    std::printf("a=%d b=%d sz=%zu\\n", a, b, q.size());
    return 0;
}
''')

pq()

def stack_family():
    add('container/stack/emplace', 'std::stack::emplace', 'C++11 emplace constructs in place on top', '''
#include <stack>
#include <string>
#include <cstdio>
struct T { int a; std::string b; T(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::stack<T> s;
    s.emplace(1, "a");
    s.emplace(2, "b");
    std::printf("sz=%zu top=%d:%s\\n", s.size(), s.top().a, s.top().b.c_str());
    return 0;
}
''')
    add('container/stack/swap', 'std::stack::swap', 'member swap exchanges stacks', '''
#include <stack>
#include <vector>
#include <cstdio>
int main() {
    std::stack<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
''')
    add('container/stack/swap2', 'std::swap(std::stack)', 'non-member swap (C++11)', '''
#include <stack>
#include <utility>
#include <cstdio>
int main() {
    std::stack<int> a, b;
    a.push(1);
    b.push(2); b.push(3);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
''')
    add('container/stack', 'std::stack (class page)', 'stack adaptor: push/pop/top/empty/size, container ctor, operator== of stacks', '''
#include <stack>
#include <deque>
#include <cstdio>
int main() {
    std::stack<int, std::deque<int> > s(std::deque<int>(2, 7));
    s.push(8);
    s.pop();
    std::stack<int> t;
    t.push(7); t.push(7);
    std::printf("sz=%zu top=%d eq=%d empty=%d\\n", s.size(), s.top(), (int)(s == t), (int)s.empty());
    return 0;
}
''')
    add('container/stack/pop', 'std::stack::pop', 'removes the top element', '''
#include <stack>
#include <cstdio>
int main() {
    std::stack<int> s;
    s.push(1); s.push(2); s.push(3);
    s.pop();
    std::printf("top=%d sz=%zu\\n", s.top(), s.size());
    return 0;
}
''')

stack_family()

add('container/queue', 'std::queue (class page)', 'queue adaptor: push/pop/front/back/size/empty, container ctor', '''
#include <queue>
#include <deque>
#include <cstdio>
int main() {
    std::queue<int> q(std::deque<int>(2, 4));
    q.push(5);
    q.pop();
    std::queue<int> r;
    r.push(4);
    std::printf("sz=%zu front=%d back=%d eq=%d\\n", q.size(), q.front(), q.back(), (int)(q == r));
    return 0;
}
''')
add('container/queue/pop', 'std::queue::pop', 'removes the front element without returning it', '''
#include <queue>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.push(1); q.push(2);
    q.pop();
    std::printf("front=%d sz=%zu\\n", q.front(), q.size());
    return 0;
}
''')

def class_pages():
    add('container/list', 'std::list (class page)', 'C++11 list: splice, sort, merge, unique, reverse, remove', '''
#include <list>
#include <cstdio>
int main() {
    std::list<int> a, b;
    a.push_back(3); a.push_back(1); a.push_back(2); a.push_back(2);
    b.push_back(0); b.push_back(5);
    a.sort();
    a.unique();
    b.sort();
    a.merge(b);
    a.reverse();
    std::printf("sz=%zu bs=%zu code=", a.size(), b.size());
    for (int x : a) std::printf("%d", x);
    std::printf("\\n");
    return 0;
}
''')
    add('container/vector', 'std::vector (class page)', 'C++11 vector: reserve/capacity/shrink_to_fit/insert/erase/clear', '''
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.reserve(8);
    std::size_t cap = v.capacity();
    for (int i = 0; i < 5; ++i) v.push_back(i * i);
    v.insert(v.begin() + 1, 99);
    v.erase(v.begin() + 2);
    v.shrink_to_fit();
    std::printf("cap=%d sz=%zu a0=%d a1=%d a2=%d back=%d\\n", (int)(cap >= 8), v.size(), v[0], v[1], v[2], v.back());
    return 0;
}
''')
    add('container/set', 'std::set (class page)', 'C++11 set: insert with hint, lower_bound/upper_bound/equal_range, erase by key', '''
#include <set>
#include <cstdio>
int main() {
    std::set<int> s;
    s.insert(3); s.insert(1); s.insert(2); s.insert(2);
    std::set<int>::iterator it = s.lower_bound(2);
    std::pair<std::set<int>::iterator, std::set<int>::iterator> r = s.equal_range(2);
    std::size_t n = s.erase(3);
    std::printf("sz=%zu lb=%d eq=%ld erased=%zu first=%d\\n", s.size(), *it, (long)std::distance(r.first, r.second), n, *s.begin());
    return 0;
}
''')
    add('container/multiset', 'std::multiset (class page)', 'C++11 multiset keeps duplicates; count, erase range, equal_range', '''
#include <set>
#include <cstdio>
int main() {
    std::multiset<int> m;
    m.insert(1); m.insert(1); m.insert(2);
    std::printf("sz=%zu count=%zu lb=%d\\n", m.size(), m.count(1), *m.lower_bound(2));
    m.erase(m.begin(), m.find(2));
    std::printf("after=%zu first=%d\\n", m.size(), *m.begin());
    return 0;
}
''')
    add('container/map', 'std::map (class page)', 'C++11 map: operator[], insert, find, erase, lower_bound, at', '''
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<std::string, int> m;
    m["b"] = 2;
    m["a"] = 1;
    m.insert(std::make_pair("c", 3));
    std::map<std::string, int>::iterator f = m.find("a");
    int v = m.at("b");
    m.erase("b");
    std::printf("sz=%zu first=%s f=%d v=%d lb=%s\\n", m.size(), m.begin()->first.c_str(), f->second, v,
                m.lower_bound("b")->first.c_str());
    return 0;
}
''')
    add('container/deque', 'std::deque (class page)', 'C++11 deque: push_back/push_front/insert/erase, random access, at() throws', '''
#include <deque>
#include <stdexcept>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(2); d.push_front(1); d.push_back(3);
    d.insert(d.begin() + 1, 9);
    int oor = 0;
    try { d.at(100); } catch (const std::out_of_range&) { oor = 1; }
    std::printf("sz=%zu a0=%d a1=%d back=%d oor=%d\\n", d.size(), d[0], d[1], d.back(), oor);
    return 0;
}
''')

class_pages()

add('container/unordered multiset/operator cmp', 'operator== / != of std::unordered_multiset', 'C++11 equality compares elements irrespective of order; multiset multiplicity matters', '''
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); a.insert(1); a.insert(2);
    b.insert(2); b.insert(1);
    b.insert(1);
    bool eq = (a == b);
    std::unordered_multiset<int> c;
    c.insert(1); c.insert(2); c.insert(2);
    std::printf("eq=%d ne=%d\\n", (int)eq, (int)(a != c));
    return 0;
}
''')

add('container/unordered multiset/swap2', 'std::swap(std::unordered_multiset)', 'C++11 non-member swap: elements and hasher/key_equal swap', '''
#include <unordered_set>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); a.insert(1);
    b.insert(2);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), *a.begin(), b.size(), *b.begin());
    return 0;
}
''')

add('container/unordered multimap/operator cmp', 'operator== / != of std::unordered_multimap', 'C++11 equality is order-independent, multiplicity sensitive', '''
#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_multimap<std::string, int> a, b;
    a.insert(std::make_pair(std::string("k"), 1));
    a.insert(std::make_pair(std::string("k"), 2));
    b.insert(std::make_pair(std::string("k"), 2));
    b.insert(std::make_pair(std::string("k"), 1));
    std::unordered_multimap<std::string, int> c;
    c.insert(std::make_pair(std::string("k"), 1));
    std::printf("eq=%d ne=%d\\n", (int)(a == b), (int)(a != c));
    return 0;
}
''')

add('container/unordered multimap/swap2', 'std::swap(std::unordered_multimap)', 'C++11 non-member swap', '''
#include <unordered_map>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_multimap<int, int> a, b;
    a.insert(std::make_pair(1, 10));
    b.insert(std::make_pair(2, 20));
    b.insert(std::make_pair(2, 21));
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\\n", a.size(), a.begin()->first, b.size(), b.begin()->first);
    return 0;
}
''')

add('container/unordered set/operator cmp', 'operator== / != of std::unordered_set', 'C++11 equality independent of iteration order', '''
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> a, b;
    a.insert(1); a.insert(2); a.insert(3);
    b.insert(3); b.insert(2); b.insert(1);
    bool eq = a == b;
    b.erase(1);
    std::printf("eq=%d ne=%d\\n", (int)eq, (int)(a != b));
    return 0;
}
''')

add('container/unordered set/swap2', 'std::swap(std::unordered_set)', 'C++11 non-member swap', '''
#include <unordered_set>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_set<int> a, b;
    a.insert(1);
    b.insert(2); b.insert(3);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu b=%zu has=%d\\n", a.size(), b.size(), (int)a.count(2));
    return 0;
}
''')

add('container/unordered map/operator cmp', 'operator== / != of std::unordered_map', 'C++11 unordered_map equality (key/value pairs, order independent)', '''
#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_map<std::string, int> a, b;
    a[std::string("x")] = 1; a[std::string("y")] = 2;
    b[std::string("y")] = 2; b[std::string("x")] = 1;
    bool eq = a == b;
    b[std::string("x")] = 9;
    std::printf("eq=%d ne=%d\\n", (int)eq, (int)(a != b));
    return 0;
}
''')

add('container/unordered map/swap2', 'std::swap(std::unordered_map)', 'C++11 non-member swap', '''
#include <unordered_map>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> a, b;
    a[1] = 10;
    b[2] = 20; b[3] = 30;
    using std::swap;
    swap(a, b);
    std::printf("a=%zu b=%zu v=%d\\n", a.size(), b.size(), a[2]);
    return 0;
}
''')

add('container/vector bool/hash', 'std::hash<std::vector<bool>>', 'hash of vector<bool> exists (C++11? tag: [vector.bool.hash]?) — probe whether the specialization is provided in -std=c++11 (it is since C++11 per cppreference; removed C++20 marked deprecated...)', '''
#include <vector>
#include <functional>
#include <cstdio>
int main() {
    std::vector<bool> a, b;
    a.push_back(true); a.push_back(false);
    b = a;
    std::hash<std::vector<bool> > h;
    bool same = h(a) == h(b);
    std::printf("same=%d\n", (int)same);
    return 0;
}
''')

add('container/vector bool', 'std::vector<bool> (class page)', 'C++11 vector<bool>: bit proxy, flip, test, swap', '''
#include <vector>
#include <cstdio>
int main() {
    std::vector<bool> v(3, false);
    v[1] = true;
    std::vector<bool>::reference r = v[1];
    v.flip();
    long n = 0;
    for (std::size_t i = 0; i < v.size(); ++i) if (v[i]) ++n;
    v[1] = true;
    std::printf("r=%d n=%ld b1=%d\\n", (int)r, n, (int)(bool)v[1]);
    return 0;
}
''')

add('utility/tuple/get', 'std::get(std::tuple)', 'C++11 tuple get by index (get<T> by type is C++14); tie unpacking', '''
#include <tuple>
#include <string>
#include <cstdio>
int main() {
    std::tuple<int, std::string, double> t(1, "two", 0.5);
    std::get<0>(t) = 10;
    std::string s = std::get<1>(t);
    int a = 0, b = 0;
    std::tie(a, b) = std::make_tuple(4, 5);
    std::printf("i=%d s=%s a=%d b=%d dd=%.1f\\n", std::get<0>(t), s.c_str(), a, b, std::get<2>(t));
    return 0;
}
''')

add('utility/pair/get', 'std::get(std::pair)', 'C++11 get(pair) by index and by type', '''
#include <utility>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> p(1, "x");
    std::get<0>(p) = 2;
    int i = std::get<0>(p);
    std::string s = std::get<1>(p);
    std::printf("i=%d s=%s\\n", i, s.c_str());
    return 0;
}
''')

add('container/deque/begin', 'std::deque::begin / cbegin', 'deque begin/end iterators, const overload', '''
#include <deque>
#include <type_traits>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2);
    d.push_front(0);
    const std::deque<int>& cd = d;
    std::deque<int>::const_iterator cb = cd.begin();
    bool same = std::is_same<decltype(cd.begin()), std::deque<int>::const_iterator>::value;
    int n = 0;
    for (std::deque<int>::iterator it = d.begin(); it != d.end(); ++it) ++n;
    *d.begin() = 5;
    std::printf("n=%d first=%d cfirst=%d same=%d\\n", n, d.front(), *cb, (int)same);
    return 0;
}
''')

add('container/deque/end', 'std::deque::end / cend', 'past-the-end iterator; empty deque begin==end', '''
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    bool e = d.begin() == d.end();
    d.push_back(1); d.push_back(2);
    const std::deque<int>& cd = d;
    std::printf("empty=%d eq=%d\\n", (int)e, (int)(d.end() == cd.cend()));
    return 0;
}
''')

add('container/deque/rbegin', 'std::deque::rbegin / crbegin', 'reverse iterator from the back', '''
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2); d.push_back(3);
    std::deque<int>::reverse_iterator r = d.rbegin();
    int a = *r;
    ++r;
    int b = *r;
    const std::deque<int>& cd = d;
    std::printf("a=%d b=%d cr=%d\\n", a, b, *cd.crbegin());
    return 0;
}
''')

add('container/deque/rend', 'std::deque::rend / crend', 'reverse past-the-end', '''
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2); d.push_back(3);
    int s = 0;
    for (std::deque<int>::reverse_iterator it = d.rbegin(); it != d.rend(); ++it) s = s * 10 + *it;
    std::printf("s=%d\\n", s);
    return 0;
}
''')

add('container/deque/emplace front', 'std::deque::emplace_front', 'C++11 emplace at the front (void return)', '''
#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_front(1, "a");
    d.emplace_front(2, "b");
    std::printf("sz=%zu f=%d:%s\\n", d.size(), d.front().a, d.front().b.c_str());
    return 0;
}
''')

add('container/deque/emplace back', 'std::deque::emplace_back', 'C++11 emplace at the back (void return)', '''
#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_back(1, "a");
    d.emplace_back(2, "b");
    std::printf("sz=%zu b=%d:%s\\n", d.size(), d.back().a, d.back().b.c_str());
    return 0;
}
''')

add('container/deque/emplace', 'std::deque::emplace', 'in-place construct at position, returns iterator', '''
#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_back(1, "one");
    d.emplace(d.end(), 2, "two");
    std::deque<P>::iterator it = d.emplace(d.begin(), 0, "zero");
    std::printf("sz=%zu ret=%d:%s first=%s\\n", d.size(), it->a, it->b.c_str(), d.front().b.c_str());
    return 0;
}
''')

add('container/deque/push back', 'std::deque::push_back', 'append to the back, size grows', '''
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1);
    d.push_back(2);
    std::printf("sz=%zu back=%d\\n", d.size(), d.back());
    return 0;
}
''')

add('container/deque/push front', 'std::deque::push_front', 'prepend, size grows', '''
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_front(1);
    d.push_front(2);
    std::printf("sz=%zu front=%d\\n", d.size(), d.front());
    return 0;
}
''')

add('container/list/push back', 'std::list::push_back', 'append; iterators to old elements stay valid', '''
#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1);
    std::list<int>::iterator it = l.begin();
    l.push_back(2);
    std::printf("sz=%zu first=%d back=%d\\n", l.size(), *it, l.back());
    return 0;
}
''')

add('container/list/push front', 'std::list::push_front', 'prepend; O(1)', '''
#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_front(1);
    l.push_front(2);
    std::printf("sz=%zu first=%d\\n", l.size(), l.front());
    return 0;
}
''')

add('container', 'Containers library (index page)', 'C++11 container requirements: value_type, iterator, cbegin/cend, swap, size, empty on vector/list/map/deque', '''
#include <vector>
#include <list>
#include <map>
#include <deque>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v(3, 1);
    std::list<int> l;
    l.push_back(2);
    std::map<int, int> m;
    m[1] = 1;
    std::deque<int> d;
    d.push_back(3);
    bool ok = std::is_same<std::vector<int>::value_type, int>::value &&
              !v.empty() && l.size() == 1 && m.count(1) == 1 && d.back() == 3;
    std::printf("ok=%d sz=%zu\\n", (int)ok, v.size());
    return 0;
}
''')

# ---------- iterator pages ----------
add('iterator/distance', 'std::distance', 'C++11 distance: random-access (O(1)) and forward (list) input iterators', '''
#include <iterator>
#include <vector>
#include <list>
#include <cstdio>
int main() {
    std::vector<int> v(5, 0);
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    std::vector<int>::difference_type a = std::distance(v.begin(), v.end());
    std::list<int>::difference_type b = std::distance(l.begin(), l.end());
    std::printf("a=%ld b=%ld\\n", (long)a, (long)b);
    return 0;
}
''')

add('iterator/move iterator/move iterator', 'std::move_iterator::move_iterator', 'C++11 move_iterator constructed from a base iterator; *it yields rvalue', '''
#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.push_back("abc");
    std::move_iterator<std::vector<std::string>::iterator> it(v.begin());
    std::string s = *it;
    std::printf("s=%s sz=%zu\\n", s.c_str(), v[0].size());
    return 0;
}
''')

add('iterator/move iterator/operator=', 'std::move_iterator::operator=', 'assignment of move_iterator; base iterator updated', '''
#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(3, 0);
    std::move_iterator<std::vector<int>::iterator> a(v.begin());
    std::move_iterator<std::vector<int>::iterator> b(v.begin() + 2);
    a = b;
    std::printf("eq=%d idx=%ld\\n", (int)(a.base() == b.base()), (long)(a.base() - v.begin()));
    return 0;
}
''')

add('iterator/move iterator/base', 'std::move_iterator::base', 'base() returns the wrapped iterator', '''
#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.push_back(1); v.push_back(2);
    std::move_iterator<std::vector<int>::iterator> it(v.begin() + 1);
    std::printf("b=%d same=%d\\n", *it.base(), (int)(it.base() == v.begin() + 1));
    return 0;
}
''')

add('iterator/move iterator/operator*', 'std::move_iterator::operator*', 'dereference yields an rvalue reference (moves value out)', '''
#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.push_back("hello");
    std::move_iterator<std::vector<std::string>::iterator> it(v.begin());
    std::string s = *it;
    std::move_iterator<std::vector<std::string>::iterator> git = it;
    std::printf("s=%s moved=%zu\\n", s.c_str(), v[0].size());
    return 0;
}
''')

add('iterator/move iterator/operator at', 'std::move_iterator::operator[]', 'random-access subscript returns rvalue reference; since C++11', '''
#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.push_back("a"); v.push_back("bb");
    std::move_iterator<std::vector<std::string>::iterator> it(v.begin());
    std::string s = it[1];
    std::printf("s=%s\\n", s.c_str());
    return 0;
}
''')

add('iterator/move iterator/operator arith', 'std::move_iterator::operator++, +=, --, -=', 'arithmetic operators advance the base iterator', '''
#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4, 0);
    v[2] = 5;
    std::move_iterator<std::vector<int>::iterator> it(v.begin());
    it += 2;
    int a = *it;
    --it;
    int b = *it;
    ++it;
    it -= 1;
    std::printf("a=%d b=%d idx=%ld\\n", a, b, (long)(it.base() - v.begin()));
    return 0;
}
''')

add('iterator/move iterator/operator+', 'operator+(std::move_iterator)', 'it + n and n + it produce a new move_iterator', '''
#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(3, 0);
    v[2] = 9;
    std::move_iterator<std::vector<int>::iterator> it(v.begin());
    std::move_iterator<std::vector<int>::iterator> a = it + 2;
    std::move_iterator<std::vector<int>::iterator> b = 1 + it;
    std::printf("a=%d b=%ld\\n", *a, (long)(b.base() - v.begin()));
    return 0;
}
''')

add('iterator/move iterator/operator-', 'operator-(std::move_iterator)', 'difference between two move_iterators; it - n', '''
#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(5, 0);
    std::move_iterator<std::vector<int>::iterator> a(v.begin() + 4), b(v.begin() + 1);
    std::vector<int>::difference_type d = a - b;
    std::move_iterator<std::vector<int>::iterator> c = a - 2;
    std::printf("d=%ld c=%ld\\n", (long)d, (long)(c.base() - v.begin()));
    return 0;
}
''')

add('utility/initializer list/begin2', 'std::begin(std::initializer_list)', 'C++11 overload: std::begin on a braced initializer_list', '''
#include <initializer_list>
#include <iterator>
#include <cstdio>
int main() {
    std::initializer_list<int> il = {1, 2, 3};
    int s = 0;
    for (std::initializer_list<int>::const_iterator it = std::begin(il); it != std::end(il); ++it) s += *it;
    std::printf("s=%d first=%d\\n", s, *std::begin(il));
    return 0;
}
''')

add('utility/initializer list/end2', 'std::end(std::initializer_list)', 'C++11 overload: std::end on a braced initializer_list', '''
#include <initializer_list>
#include <iterator>
#include <cstdio>
int main() {
    std::initializer_list<int> il = {4, 5};
    auto d = std::end(il) - std::begin(il);
    std::printf("d=%ld last=%d\\n", (long)d, *(std::end(il) - 1));
    return 0;
}
''')
