Root cause + a fix (tested locally, ftlc 0.5.5 source).

**Where**: `src/front/parse_decls.cpp`, in the `in_pattern_` branch of `decl_spec()` that handles `decltype(...)`:

```cpp
if (n == "decltype" && cxx() && peek(1).kind == Tok::LParen && in_pattern_) {
    next();
    ... skip_parens(); ...
    base = void_type;                     // <- pattern placeholder
    ...
    if (dep || (is(Tok::ColonColon) && ...)) { ...; base = dep_type(); }
    continue;                             // <- always: pos_ stays after ')'
}
```

In template-parameter pattern parsing (`in_pattern_`), a `decltype(...)` that is **not** dependent is still consumed and its `base` is left as the pattern placeholder `void_type` (the placeholder used for dependent decltypes while parsing the pattern). The real type is supposed to be resolved later, but when the pattern is instantiated the declared parameter type is computed from that pattern; for a plain (non-class) type `decltype(1)` the pattern's `void_type` placeholder is what reaches the declarator, and `declared_array()` (src/front/parser_state.cpp:415) then reports `creating array of 'void'`.

Why class `decltype(Z{})` works but `decltype(1)` fails: `decltype(1)` is parsed at pattern time as `void_type`, whereas class `decltype(Z{})` goes through the later `decl_spec` branch / gets re-parsed with the actual type.

**Fix**: when the pattern-time `decltype(...)` is not dependent (i.e. `dep` is false and it is not followed by `::`), rewind `pos_` to the `decltype` token and let the ordinary (non-pattern fast-path) `decltype` branch below parse it normally, so `base` becomes the real type instead of the `void_type` placeholder:

```diff
                 if (n == "decltype" && cxx() && peek(1).kind == Tok::LParen && in_pattern_) {
+                    usize dp_save = pos_;
                     next();
                     bool dep = false;
@@
                     if (dep || (is(Tok::ColonColon) && peek(1).kind == Tok::Ident)) {
                         while (is(Tok::ColonColon) && peek(1).kind == Tok::Ident) pos_ += 2;
                         base = dep_type();
+                        continue;
                     }
-                    continue;
+                    pos_ = dp_save;
                 }
```

**Verification** (built `src/unity.cpp -static` with the patch, compile the reproducer and negative checks):

- reproducer (`template<class T> void f(decltype([]{}) (*s)[4]) {} int main(){ f<int>(nullptr); }`): before `error: creating array of 'void'` → after: rc 0
- variants that were failing now accepted: `decltype([]{}) s[4]`, `decltype([]{}) (*s)[sizeof(T)] = nullptr`, `decltype(1) (*s)[4]`, `decltype([]{}) (*s)[4]` with `f<int>(nullptr)`
- invalid code still rejected: `void f(void x[4]) {}` → `error: creating array of 'void'` (rc 1)
- no regression: all 53 programs in `src/tools/train` compile with the same rc before/after; `hello.c`, iostream/vector/sort probes and the C++23 lambda/coroutine probe set still compile and run.

Patch applies to master (04df8fc, "ftlc 0.5.5"). Happy to send it as a PR if you want.

Note: same family issue #1181 (`template<> void A::foo<decltype(+[]{})>(...)` → `'foo' is not a static data member of 'A'`) also reproduces with `decltype(1)` — it is not lambda-specific either.
