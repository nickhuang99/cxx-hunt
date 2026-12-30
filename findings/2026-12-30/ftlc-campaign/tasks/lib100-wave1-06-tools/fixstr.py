def fix_newlines(code):
    out = []
    in_str = False
    in_chr = False
    esc = False
    for ch in code:
        if in_str:
            if esc:
                out.append(ch); esc = False; continue
            if ch == '\\':
                out.append(ch); esc = True; continue
            if ch == '"':
                in_str = False; out.append(ch); continue
            if ch == '\n':
                out.append('\\n'); continue
            out.append(ch); continue
        if in_chr:
            out.append(ch)
            if esc: esc = False
            elif ch == '\\': esc = True
            elif ch == "'": in_chr = False
            continue
        if ch == '"':
            in_str = True; out.append(ch); continue
        if ch == "'":
            in_chr = True; out.append(ch); continue
        out.append(ch)
    return ''.join(out)
