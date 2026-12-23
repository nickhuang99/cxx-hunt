# cpp/utility/expected/bad_expected_access — example rewritten (revid 192626 / 192627)

Operator: the old example ("make a bad expected, call value(), catch") is too shallow —
bad_expected_access only makes sense in a real workflow with std::expected.

New example (a self-contained file → port workflow, `|p=true`, output deterministic):
- `read_file(path) -> expected<string,string>` — open failure / empty file → unexpected(msg)
- `parse_port(text) -> expected<int,string>` — stoi failure / range / trailing chars → unexpected
- `load_port(path)` calls `.value()` on the intermediate result (trusting the file read):
  on error it throws `std::bad_expected_access<std::string>` carrying the message
- main writes app.conf ("8080\n") then loops over {"app.conf","missing.conf"};
  `catch (const std::bad_expected_access<std::string>& e)` prints e.error()

Output (verified GCC 14.4 / 15.3 / 16.2, -std=c++23 -O2 -Wall -Wextra -pedantic):
```
app.conf -> port 8080
missing.conf -> bad_expected_access: cannot open missing.conf
```
A follow-up edit (192627) put the description on one line so the `|`-prefixed template
parameter parses cleanly (multi-line description rendered stray whitespace/blank line).
