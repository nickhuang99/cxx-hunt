# cpp/memory/inout_ptr_t example prints "version: 2" — initial value is 1, not bug

Page current revid 192509 (2026-12-23T18:20:26Z, Cubbi, "fix leak in the new example"):
  auto p = std::make_unique<Widget>(1);   // starts at 1
  int upgrade(Widget** w){ int old_version=(*w)->version; delete *w; *w=new Widget{old_version+1}; return 0; }
  → rc: 0, version: 2  (1 + 1)
Measured GCC 16.2 -std=c++23:
  start 1 → rc: 0, version: 2 (matches page)
  start 0 (patched) → rc: 0, version: 1
My original Person example (revid 192310, 2026-12-20) was replaced by Cubbi's Widget/upgrade example.
Offered operator to change initial value to 0 (→ output 1); awaiting his word (respect maintainer).
Reply msgid: gopi-163-hp-ec87772fb307@163.com
