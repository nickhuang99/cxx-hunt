// INI provider plugin: __import("config.ini") emits typed constexpr constants.
#include "plugin/plugin.h"

namespace Ftl::Plugins::Ini {
using Ftl::Plugin::FileIn;
using Ftl::Plugin::Out;

enum class Ty : u8 { Str, Int, Dbl, Bool };

struct Val {
    Ty ty = Ty::Str;
    String text;      // for Str: already unescaped text; else the token text
    u32 at = 0, len = 0;
};

struct Key {
    String name;
    u32 at = 0, len = 0;
    Vec<Val> vals;
};

struct Sect {
    String name;
    u32 at = 0;
    Vec<Key> keys;
};

static String trimv(StringView s, u32& base) {
    usize b = 0, e = s.size();
    while (b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) ++b;
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r' || s[e - 1] == '\n')) --e;
    base += static_cast<u32>(b);
    return String(s.substr(b, e - b));
}

static bool plain_ident(const String& s) {
    if (s.empty()) return false;
    char c = s[0];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')) return false;
    for (char ch : s)
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_'))
            return false;
    return true;
}

static bool parse_int(StringView t, long long* out) {
    if (t.empty()) return false;
    usize i = 0; bool neg = false;
    if (t[i] == '-' || t[i] == '+') { neg = t[i] == '-'; ++i; }
    if (i == t.size()) return false;
    if (t.size() - i > 2 && t[i] == '0' && (t[i + 1] == 'x' || t[i + 1] == 'X')) {
        long long v = 0; i += 2;
        for (; i < t.size(); ++i) {
            char c = t[i]; int d;
            if (c >= '0' && c <= '9') d = c - '0';
            else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
            else return false;
            v = v * 16 + d;
        }
        *out = neg ? -v : v;
        return true;
    }
    long long v = 0;
    for (; i < t.size(); ++i) {
        char c = t[i];
        if (c < '0' || c > '9') return false;
        v = v * 10 + (c - '0');
    }
    *out = neg ? -v : v;
    return true;
}

static bool parse_dbl(const StringView t, double* out) {
    usize i = 0, n = t.size();
    bool neg = false;
    if (i < n && (t[i] == '-' || t[i] == '+')) { neg = t[i] == '-'; ++i; }
    usize dig = 0;
    for (; i < n && t[i] >= '0' && t[i] <= '9'; ++i) ++dig;
    if (i < n && t[i] == '.') { ++i; for (; i < n && t[i] >= '0' && t[i] <= '9'; ++i) ++dig; }
    if (dig == 0) return false;
    if (i < n && (t[i] == 'e' || t[i] == 'E')) {
        ++i;
        if (i < n && (t[i] == '-' || t[i] == '+')) ++i;
        usize ed = 0;
        for (; i < n && t[i] >= '0' && t[i] <= '9'; ++i) ++ed;
        if (ed == 0) return false;
    }
    if (i != n) return false;
    double v = 0; int frac = 0; bool in_frac = false, in_exp = false; int exp = 0; bool eneg = false; bool esign = false;
    for (char c : StringView(t).substr(neg || (!t.empty() && t[0] == '+') ? 1 : 0)) {
        if (c == '.') { in_frac = true; continue; }
        if (c == 'e' || c == 'E') { in_exp = true; continue; }
        if (in_exp) {
            if (c == '-') { eneg = true; continue; }
            if (c == '+') { esign = true; (void)esign; continue; }
            exp = exp * 10 + (c - '0');
            continue;
        }
        if (in_frac) { v = v * 10 + (c - '0'); ++frac; }
        else v = v * 10 + (c - '0');
    }
    while (frac-- > 0) v /= 10.0;
    if (in_exp) { for (int k = 0; k < exp; ++k) v = eneg ? v / 10.0 : v * 10.0; }
    *out = neg ? -v : v;
    return true;
}

static Val classify(const String& tok, u32 at) {
    Val v;
    v.at = at; v.len = static_cast<u32>(tok.size());
    if (tok == "true" || tok == "false") { v.ty = Ty::Bool; v.text = tok; return v; }
    if (tok.size() >= 2 && (tok.front() == '"' || tok.front() == '\'') && tok.back() == tok.front()) {
        v.ty = Ty::Str;
        v.text = tok.substr(1, tok.size() - 2);
        return v;
    }
    long long iv;
    if (parse_int(tok, &iv)) { v.ty = Ty::Int; v.text = std::to_string(iv); return v; }
    double dv;
    if (parse_dbl(tok, &dv)) { v.ty = Ty::Dbl; v.text = tok; return v; }
    // Unquoted text: accept as Str, but flag tokens that start like a number yet are not valid.
    if (!tok.empty() && ((tok[0] >= '0' && tok[0] <= '9') || tok[0] == '-' || tok[0] == '+')) {
        v.ty = Ty::Str;
        v.text = "\x01";   // mark
        return v;
    }
    v.ty = Ty::Str;
    v.text = tok;
    return v;
}

void provide(const FileIn& in, Out& out) {
    StringView b = in.bytes;
    Vec<Sect> sects;
    sects.push_back({String("global"), 0, {}});
    u32 pos = 0;
    bool failed = false;
    while (pos < b.size()) {
        usize nl = b.find('\n', pos);
        u32 line_end = static_cast<u32>(nl == StringView::npos ? b.size() : nl);
        StringView line = b.substr(pos, line_end - pos);
        // strip comment
        usize hash = line.find(';');
        usize hash2 = line.find('#');
        usize cut = hash;
        if (hash2 != StringView::npos && (cut == StringView::npos || hash2 < cut)) cut = hash2;
        if (cut != StringView::npos) line = line.substr(0, cut);
        u32 base = 0;
        String t = trimv(line, base);
        u32 at = static_cast<u32>(pos + base);
        if (!t.empty()) {
            if (t.front() == '[') {
                if (t.back() != ']') { in.error(at, "unterminated section header", static_cast<u32>(t.size())); failed = true; break; }
                String name = t.substr(1, t.size() - 2);
                String name_t = name;
                u32 dummy = 0; name_t = trimv(name_t, dummy);
                if (!plain_ident(name_t)) { in.error(at + 1, "section name '" + name_t + "' is not an identifier", static_cast<u32>(name_t.size())); failed = true; break; }
                sects.push_back({name_t, at, {}});
                pos = nl == StringView::npos ? b.size() : nl + 1;
                continue;
            }
            usize eq = t.find('=');
            if (eq == StringView::npos) { in.error(at, "expected 'key = value'", static_cast<u32>(t.size())); failed = true; break; }
            u32 kb = 0;
            String key = trimv(StringView(t).substr(0, eq), kb);
            if (!plain_ident(key)) { in.error(at, "key '" + key + "' is not an identifier", static_cast<u32>(key.size())); failed = true; break; }
            String rhs = t.substr(eq + 1);
            u32 rb = 0;
            rhs = trimv(rhs, rb);
            u32 val_at = at + static_cast<u32>(eq + 1) + rb;
            // duplicate key in the same section?
            for (const Key& k : sects.back().keys)
                if (k.name == key) { in.error(at, "duplicate key '" + key + "' in section '" + sects.back().name + "'", static_cast<u32>(key.size())); failed = true; break; }
            if (failed) break;
            Key k;
            k.name = key; k.at = at; k.len = static_cast<u32>(key.size());
            if (rhs.front() == '[' && rhs.back() == ']') {
                StringView inner = StringView(rhs).substr(1, rhs.size() - 2);
                u32 cur = 0;
                while (cur <= inner.size()) {
                    usize comma = inner.find(',', cur);
                    u32 cb = 0;
                    String tok = trimv(inner.substr(cur, comma == StringView::npos ? inner.size() - cur : comma - cur), cb);
                    if (!tok.empty()) k.vals.push_back(classify(tok, static_cast<u32>(val_at + 1 + cb)));
                    if (comma == StringView::npos) break;
                    cur = static_cast<u32>(comma + 1);
                }
                if (k.vals.empty()) { in.error(val_at, "empty array", 2); failed = true; break; }
            } else {
                if (rhs.empty()) { in.error(at, "missing value for '" + key + "'", static_cast<u32>(key.size())); failed = true; break; }
                Val cv = classify(rhs, val_at);
            if (cv.ty == Ty::Str && cv.text == "\x01") {
                in.error(val_at, "invalid number '" + rhs + "'", static_cast<u32>(rhs.size()));
                failed = true;
                break;
            }
            k.vals.push_back(cv);
            }
            sects.back().keys.push_back(std::move(k));
        }
        pos = nl == StringView::npos ? b.size() : nl + 1;
    }
    if (failed) return;
    // emit
    for (const Sect& s : sects) {
        if (s.name != "global" && s.keys.empty()) continue;
        out.code("namespace ini_" + s.name + " {", s.at ? s.at : 0);
        for (const Key& k : s.keys) {
            out.code("static constexpr", k.at);
            if (k.vals.size() > 1) {
                Ty t0 = k.vals[0].ty;
                bool same = true;
                for (const Val& v : k.vals) if (v.ty != t0) same = false;
                if (!same) {
                    in.error(k.at, "array '" + k.name + "' has mixed element types", k.len);
                    return;
                }
                const char* tn = t0 == Ty::Str ? "std::string_view" : t0 == Ty::Int ? "long" : t0 == Ty::Dbl ? "double" : "bool";
                out.code(String(tn) + " " + k.name + "[] = {", k.at);
                for (size_t i = 0; i < k.vals.size(); ++i) {
                    const Val& v = k.vals[i];
                    if (v.ty == Ty::Str) out.string(v.text, v.at);
                    else out.code(v.text, v.at);
                    if (i + 1 < k.vals.size()) out.code(", ", v.at);
                }
                out.code("};", k.at);
            } else {
                const Val& v = k.vals[0];
                const char* tn = v.ty == Ty::Str ? "std::string_view" : v.ty == Ty::Int ? "long" : v.ty == Ty::Dbl ? "double" : "bool";
                out.code(String(tn) + " " + k.name + " = ", k.at);
                if (v.ty == Ty::Str) out.string(v.text, v.at);
                else out.code(v.text, v.at);
                out.code(";", k.at);
            }
        }
        out.code("}", s.at ? s.at : 0);
    }
}

} // namespace Ftl::Plugins::Ini

FTLC_PLUGIN({.name = "ini", .providers = {".ini"}, .provide = Ftl::Plugins::Ini::provide,
             .support_headers = {"string_view"}});
