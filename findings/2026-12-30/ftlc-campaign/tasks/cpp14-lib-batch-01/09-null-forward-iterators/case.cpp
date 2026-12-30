// N3644 — Null forward iterators (C++14): a value-initialized forward iterator compares equal
// to another value-initialized iterator of the same type (and usable with == / !=).
#include <array>
#include <cstdio>
#include <deque>
#include <forward_list>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

int main() {
  std::vector<int>::iterator va{}, vb{};
  std::vector<int>::const_iterator vca{};
  std::string::iterator sa{}, sb{};
  std::list<int>::iterator la{}, lb{};
  std::forward_list<int>::iterator fa{}, fb{};
  std::deque<int>::iterator da{}, db{};
  std::set<int>::iterator sta{}, stb{};
  std::map<int, int>::iterator ma{}, mb{};
  std::array<int, 3>::iterator aa{}, ab{};

  bool eq = (va == vb);
  bool ne = (va != vb);
  bool same_const = (va == vca);  // iterator converts to const_iterator; both null
  bool s_eq = (sa == sb);
  bool l_eq = (la == lb);
  bool f_eq = (fa == fb);
  bool d_eq = (da == db);
  bool st_eq = (sta == stb);
  bool m_eq = (ma == mb);
  bool a_eq = (aa == ab);

  // empty containers: begin() == end()
  std::vector<int> ev;
  std::forward_list<int> ef;
  bool empty_begin_end = (ev.begin() == ev.end()) && (ef.begin() == ef.end());

  // null iterator stays null after a value-initialized copy / default construction
  std::vector<int>::iterator vc = va;
  bool copy_eq = (vc == vb);

  std::printf("eq=%d ne=%d same_const=%d s=%d l=%d f=%d d=%d st=%d m=%d a=%d empty_beg_end=%d copy=%d\n",
              (int)eq, (int)ne, (int)same_const, (int)s_eq, (int)l_eq, (int)f_eq, (int)d_eq, (int)st_eq,
              (int)m_eq, (int)a_eq, (int)empty_begin_end, (int)copy_eq);
  return 0;
}
