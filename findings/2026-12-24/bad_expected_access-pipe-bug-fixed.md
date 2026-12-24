# Real bug in my bad_expected_access example: raw `||` broke the {{example}} template (revid 192675)

Operator's screenshot showed the compiled example failing at line 18:
`if (!std::getline(in, line)` — "expected ')' at end of input".

Root cause (NOT cache): the wikitext code used raw `||` (logical-or):
  if (!std::getline(in, line) || line.empty())
  if (used != text.size() || port < 1 || port > 65535)
`|` is the template parameter separator of {{example}}, so everything after `||` was
swallowed as template parameters and the rendered code was truncated at that line.

Fix (revid 192675, 2026-12-24T01:30:35Z, Nickhuang99): escape as {{!!}} (as cppreference's
own pages do, e.g. cpp/io/basic_istream/ignore: `input.eof() {{!!}} input.bad()`):
  if (!std::getline(in, line) {{!!}} line.empty())
  if (used != text.size() {{!!}} port < 1 {{!!}} port > 65535)

Verification: action=parse rendered example now 1805 bytes containing parse_port, load_port
and both `||`; compiled with GCC 16.2 -std=c++23 and ran:
  app.conf -> port 8080
  missing.conf -> bad_expected_access: cannot open missing.conf
Scanned my other edited pages (stof 192631 [no raw | in code], make_exception_ptr 192629,
12-24 batch 5 pages) — none contain raw `||` in code.
Earlier attribution to Cloudflare cache was wrong; the CDN merely still serves the
truncated revision until it expires (?cb= gets 192675 immediately).
