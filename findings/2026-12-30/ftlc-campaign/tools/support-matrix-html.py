#!/usr/bin/env python3
"""FTLC C++ support-matrix HTML generator.

Two layers, both read from the campaign corpus:
 1. Language features: matrix/cppNN-lang-raw.tsv (name/papers/gcc/clang/msvc)
    joined with tasks/cpp*-lang-batch-*/batch-result.tsv (verdict, note).
 2. Library member pages: matrix/since-members.json + since-members2.json
    (3672 pages) joined with tasks/*/batch-result.tsv (approximate join,
    same normalization as tools/lib-untested.py).

Rule (nick 2026-12-31): pass = supported; fail (DIFF / rejected / unsupported)
= NOT supported; untested = blank (—).

Run from findings/2026-12-30/ftlc-campaign/:
    python3 tools/support-matrix-html.py [--out PATH]
Default out: ../../../out/support-matrix.html (cxx-hunt/out/support-matrix.html).
"""
import glob, json, os, re, sys, datetime, html, collections

CAMPAIGN = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(CAMPAIGN)))  # cxx-hunt
OUT = os.path.join(ROOT, 'out', 'support-matrix.html')
VERSION = '0.5.9'
STDS = ['11', '14', '17', '20', '23', '26']
STD_LABEL = {'11': 'C++11', '14': 'C++14', '17': 'C++17', '20': 'C++20',
             '23': 'C++23', '26': 'C++26'}
STD_CPREF = {'11': 'https://en.cppreference.com/w/cpp/compiler_support/11',
             '14': 'https://en.cppreference.com/w/cpp/compiler_support/14',
             '17': 'https://en.cppreference.com/w/cpp/compiler_support/17',
             '20': 'https://en.cppreference.com/w/cpp/compiler_support/20',
             '23': 'https://en.cppreference.com/w/cpp/compiler_support/23',
             '26': 'https://en.cppreference.com/w/cpp/compiler_support/26'}
STD_CPREF_LIB = {'11': 'https://en.cppreference.com/w/cpp/header',
                 '14': 'https://en.cppreference.com/w/cpp/header',
                 '17': 'https://en.cppreference.com/w/cpp/header',
                 '20': 'https://en.cppreference.com/w/cpp/header',
                 '23': 'https://en.cppreference.com/w/cpp/header',
                 '26': 'https://en.cppreference.com/w/cpp/header'}


def norm(s):
    s = re.sub(r'\s+', ' ', s.strip().lower())
    s = re.sub(r'(\s*\(ftm\)\*?)+', '', s)
    s = re.sub(r'\*+', '', s).strip()
    return s


def pagekey(s):
    return s.strip().lower().replace(' ', '_')[:40]


def load_lang_rows():
    """Return {std: [ {name, papers, verdict, note, gcc, clang} ]}."""
    out = {}
    for std in STDS:
        raw = []
        path = os.path.join(CAMPAIGN, 'matrix', f'cpp{std}-lang-raw.tsv')
        for l in open(path, encoding='utf-8'):
            c = l.rstrip('\n').split('\t')
            if len(c) < 2 or 'paper' in c[1].lower():
                continue
            raw.append({'name': c[0].strip(), 'papers': c[1].strip(), 'gcc': c[2].strip() if len(c) > 2 else '', 'clang': c[3].strip() if len(c) > 3 else ''})
        # test rows for this std
        rows = []
        pats = [f'cpp{std}-lang-batch-*', f'cpp{std}-batch-*']
        files = []
        for pat in pats:
            files += glob.glob(os.path.join(CAMPAIGN, 'tasks', pat, 'batch-result.tsv'))
        for f in sorted(files):
            ls = open(f, encoding='utf-8').read().splitlines()
            hdr = ls[0].split('\t') if ls else []
            if hdr and hdr[0].strip() == 'feature_id':
                ls = ls[1:]
            for l in ls:
                c = l.split('\t')
                if len(c) >= 9:
                    rows.append({'fid': c[0].strip(), 'feature': c[1].strip(), 'paper': c[2].strip(), 'gcc_cc': c[3].strip(), 'clang_cc': c[4].strip(), 'ftlc_cc': c[5].strip(), 'run_same': c[6].strip(), 'verdict': c[7].strip(), 'note': c[8].strip()})
        bykey = {}
        for r in rows:
            for k in (norm(r['fid']), norm(r['feature']), norm(r['paper'])):
                bykey.setdefault(k, r)
        feats = []
        for it in raw:
            r = bykey.get(norm(it['name'])) or bykey.get(norm(it['papers']))
            rec = dict(it)
            rec['verdict'] = r['verdict'] if r else ''
            rec['note'] = r['note'] if r else ''
            rec['ftlc_cc'] = r['ftlc_cc'] if r else ''
            rec['row'] = r
            feats.append(rec)
        out[std] = feats
    return out


def load_lib_pages():
    """Return {std: [(page, title)]} (the 3672-page universe)."""
    m = {}
    for f in ('since-members.json', 'since-members2.json'):
        for k, v in json.load(open(os.path.join(CAMPAIGN, 'matrix', f), encoding='utf-8')).items():
            m.setdefault(k, []).extend(v)
    excl = ('language/', 'compiler support', 'symbol index', 'keyword/', 'preprocessor/')
    out = {}
    for std, lst in m.items():
        seen = set()
        pages = []
        for p, t, _flag in lst:
            p2 = p[4:] if p.startswith('cpp/') else p
            if any(p2.lower().startswith(e) for e in excl):
                continue
            if (p2, t) in seen:
                continue
            seen.add((p2, t))
            pages.append((p2, t))
        out[std] = pages
    return out


def load_lib_rows():
    """Return nk(page-or-title) -> row for the library member pages.

    Sources, in the same order the campaign corpus recorded them:
      1. tasks/lib-01..088/features.py  (page= field aligned by position to
         tasks/lib-NNN/batch-result.tsv)
      2. tasks/*.features.txt 3-column tables (feature, page, C++NN) aligned
         to the same-stem batch-result.tsv
      3. tasks/cppNN-lib-batch-N.brief.md fenced tables (feature, page, C++NN)
      4. matrix/untested-100-batches.tsv positional page list vs lib-NNN rows
      5. the row columns themselves (fid / feature text)
    The key is the normalized page name, so a page is found whether matched by
    page path or title.
    """
    def nk(x):
        return re.sub(r'\s+', ' ', x.strip().lower())

    km = {}

    def add(page, row):
        if page and len(row) >= 9:
            # HP 2026-12-31: only a REAL run counts as tested. not_run rows, and rows where
            # any compiler ended with cc 99 (spawn error) or 124 (timeout), stay untested (blank).
            v = (row[7] or '').strip()
            bad = v == 'not_run' or any((row[k] or '').strip() in ('99', '124') for k in (3, 4, 5))
            if bad:
                row = list(row) + [''] if len(row) == 9 else list(row)
                row[7] = ''
            km.setdefault(nk(page), row)

    # 1. features.py (lib-001..088)
    for i in range(1, 89):
        d = os.path.join(CAMPAIGN, 'tasks', f'lib-{i:03d}')
        fp = os.path.join(d, 'features.py')
        bf = os.path.join(d, 'batch-result.tsv')
        if not (os.path.exists(fp) and os.path.exists(bf)):
            continue
        pages = re.findall(r'page="([^"]+)"', open(fp, encoding='utf-8').read())
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines() if l.strip()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        for j, pg in enumerate(pages):
            if j < len(tr):
                add(pg, tr[j])
    # 2. features.txt 3-column
    for f in glob.glob(os.path.join(CAMPAIGN, 'tasks', '*.features.txt')):
        d = f[:-len('.features.txt')]
        bf = os.path.join(d, 'batch-result.tsv')
        if not os.path.exists(bf):
            continue
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        lines = [l.rstrip('\n').split('\t') for l in open(f, encoding='utf-8')]
        if lines and lines[0][0].strip().lower() == 'feature':
            lines = lines[1:]
        if lines and len(lines[0]) >= 3 and lines[0][2].startswith('C++'):
            for i, c in enumerate(lines):
                if i < len(tr):
                    add(c[1], tr[i])
    # 3. brief fenced tables
    for b in glob.glob(os.path.join(CAMPAIGN, 'tasks', 'cpp*-lib-batch-*.brief.md')):
        d = b[:-len('.brief.md')]
        bf = os.path.join(d, 'batch-result.tsv')
        if not os.path.exists(bf):
            continue
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        inf = False
        i = 0
        for l in open(b, encoding='utf-8').read().splitlines():
            if l.startswith('```'):
                inf = not inf
                continue
            if inf and '\t' in l:
                c = l.split('\t')
                if c[0].strip() == 'feature':
                    continue
                if i < len(tr) and len(c) > 2:
                    add(c[1], tr[i])
                i += 1
    # 4. untested-100-batches.tsv positional
    for r in [l.rstrip('\n').split('\t') for l in open(os.path.join(CAMPAIGN, 'matrix', 'untested-100-batches.tsv'), encoding='utf-8')][1:]:
        bid = r[0]
        pages = [x.strip() for x in r[3].split(',')]
        bf = os.path.join(CAMPAIGN, 'tasks', bid, 'batch-result.tsv')
        if not os.path.exists(bf):
            continue
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        for j, pg in enumerate(pages):
            if j < len(tr):
                add(pg, tr[j])
    # 4b. wave-2/3 (lib-101..196): pages.tsv positional (page list) vs batch-result.tsv rows
    for i in range(101, 197):
        pf = os.path.join(CAMPAIGN, 'tasks', f'lib-{i}', 'pages.tsv')
        bf = os.path.join(CAMPAIGN, 'tasks', f'lib-{i}', 'batch-result.tsv')
        if not (os.path.exists(pf) and os.path.exists(bf)):
            continue
        pl = [l.rstrip('\n').split('\t') for l in open(pf, encoding='utf-8') if l.strip()]
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines() if l.strip()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        for j, prow in enumerate(pl):
            if j >= len(tr):
                break
            if len(prow) > 1:
                add(prow[1], tr[j])
    # 5. row columns themselves
    for f in glob.glob(os.path.join(CAMPAIGN, 'tasks', '*', 'batch-result.tsv')):
        if '-lang-' in os.path.basename(os.path.dirname(f)):
            continue
        for l in open(f, encoding='utf-8'):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 9 and c[0] != 'feature_id':
                add(c[0], c)
                add(c[1], c)
    return km, nk


def lib_row_for(km, nk, page, title):
    return km.get(nk(page)) or km.get(nk(title))


def lib_tested_pks():
    """The same 'tested' set tools/lib-untested.py builds (pk-normalized)."""
    def pk(s):
        return s.strip().lower().replace(' ', '_')[:40]
    tested = set()
    for f in glob.glob(os.path.join(CAMPAIGN, 'tasks', '*.features.txt')):
        for l in open(f, encoding='utf-8'):
            c = l.split('\t')
            if len(c) >= 2 and 'feature' not in c[0].lower():
                tested.add(pk(c[0]))
                tested.add(pk(c[1]))
    for f in glob.glob(os.path.join(CAMPAIGN, 'tasks', '*', 'batch-result.tsv')):
        for l in open(f, encoding='utf-8'):
            c = l.split('\t')
            if len(c) < 9:
                continue
            v = (c[7] or '').strip()
            if v == 'not_run' or any((c[k] or '').strip() in ('99', '124') for k in (3, 4, 5)):
                continue  # HP 2026-12-31: not a real run -> stays untested
            if not v:
                continue  # blanked by add(): not a real run
            for x in c[:2]:
                tested.add(pk(x))
    # wave-2/3: pages.tsv positional (page path) joined to batch-result.tsv
    for i in range(101, 197):
        pf = os.path.join(CAMPAIGN, 'tasks', f'lib-{i}', 'pages.tsv')
        bf = os.path.join(CAMPAIGN, 'tasks', f'lib-{i}', 'batch-result.tsv')
        if not (os.path.exists(pf) and os.path.exists(bf)):
            continue
        pl = [l.rstrip('\n').split('\t') for l in open(pf, encoding='utf-8') if l.strip()]
        tr = [l.rstrip('\n').split('\t') for l in open(bf, encoding='utf-8').read().splitlines() if l.strip()]
        if tr and tr[0][0] == 'feature_id':
            tr = tr[1:]
        for j, prow in enumerate(pl):
            if j >= len(tr) or len(prow) < 2:
                continue
            c = tr[j]
            if len(c) < 9:
                continue
            v = (c[7] or '').strip()
            if v == 'not_run' or any((c[k] or '').strip() in ('99', '124') for k in (3, 4, 5)):
                continue
            if not v:
                continue
            tested.add(pk(prow[1]))
    return tested


def verdict_class(v):
    v = (v or '').strip()
    if not v:
        return 'untested'
    if v.startswith('支持'):
        return 'ok'
    return 'no'


def verdict_glyph(v):
    v = (v or '').strip()
    if not v:
        return '—'
    if v.startswith('支持'):
        return '✔'
    return '✘'


def esc(s):
    return html.escape(s or '', quote=True)


def papers_html(p):
    p = (p or '').strip()
    if not p or p == '-':
        return '—'
    parts = []
    for tok in re.findall(r'[A-Z]+\d+R\d+|[A-Z]+\d+', p):
        parts.append(f'<a href="https://wg21.link/{esc(tok.lower())}" target="_blank" rel="noopener">{esc(tok)}</a>')
    return ', '.join(parts) if parts else esc(p)


def issues_html(text):
    if not text:
        return ''
    nums = []
    for m in re.finditer(r'#(\d{3,5})', text):
        n = m.group(1)
        if n not in nums:
            nums.append(n)
    return ' '.join(f'<a href="https://github.com/rysana-os/ftlc/issues/{n}" target="_blank" rel="noopener">#{n}</a>' for n in nums)


def ftm_html(text):
    if not text:
        return ''
    ms = []
    for m in re.finditer(r'__cpp_[A-Za-z0-9_]+', text):
        if m.group(0) not in ms:
            ms.append(m.group(0))
    return ' '.join(f'<code>{esc(x)}</code>' for x in ms)


def main():
    outpath = OUT
    if '--out' in sys.argv:
        outpath = sys.argv[sys.argv.index('--out') + 1]
    lang = load_lang_rows()
    pages = load_lib_pages()
    librows, nk = load_lib_rows()
    testedpks = lib_tested_pks()

    def pk(x):
        return x.strip().lower().replace(' ', '_')[:40]

    n_lang = sum(len(v) for v in lang.values())
    lang_ok = sum(1 for v in lang.values() for f in v if verdict_class(f['verdict']) == 'ok')
    lang_no = sum(1 for v in lang.values() for f in v if verdict_class(f['verdict']) == 'no')
    lang_un = sum(1 for v in lang.values() for f in v if verdict_class(f['verdict']) == 'untested')
    n_lib = sum(len(v) for v in pages.values())
    lib_ok = lib_no = lib_un = 0
    lib_std_stats = {}
    for std in STDS:
        so = sn = su = 0
        for p, t in pages[std]:
            row = lib_row_for(librows, nk, p, t)
            tested = pk(p) in testedpks
            if not tested:
                cls = 'untested'
            elif row is not None:
                cls = verdict_class(row[7])
            else:
                cls = 'no'
            if cls == 'ok':
                so += 1
                lib_ok += 1
            elif cls == 'no':
                sn += 1
                lib_no += 1
            else:
                su += 1
                lib_un += 1
        lib_std_stats[std] = (so, sn, su)

    now = datetime.datetime.now().strftime('%Y-%m-%d %H:%M %Z').strip()
    h = []
    a = h.append
    a('<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">')
    a('<meta name="viewport" content="width=device-width, initial-scale=1">')
    a('<title>FTLC C++ support matrix</title>')
    a('''<style>
:root{--ok:#1a7f37;--no:#b42318;--un:#d0d7de;--bd:#d0d7de;--bg:#fff;--fg:#1f2328;--mut:#57606a}
*{box-sizing:border-box}
body{margin:0;font:14px/1.45 -apple-system,BlinkMacSystemFont,"Segoe UI",Helvetica,Arial,sans-serif;color:var(--fg);background:var(--bg)}
header{max-width:1400px;margin:0 auto;padding:24px 20px 8px}
h1{margin:0 0 4px;font-size:24px}
h2{margin:28px 0 6px;font-size:20px;border-bottom:2px solid var(--bd);padding-bottom:4px}
h3{margin:18px 0 6px;font-size:16px}
.sub{color:var(--mut);margin:2px 0}
.legend{display:flex;gap:18px;margin:10px 0;flex-wrap:wrap}
.legend b{font-size:15px}
.ok{color:var(--ok);font-weight:600}.no{color:var(--no);font-weight:600}.un{color:var(--mut)}
nav.toc{margin:10px 0;font-size:13px}
nav.toc a{margin-right:10px}
table{border-collapse:collapse;width:100%;margin:6px 0 18px;font-size:13px}
th,td{border:1px solid var(--bd);padding:3px 6px;text-align:left;vertical-align:top}
th{background:#f6f8fa;position:sticky;top:0;z-index:1}
td.feature{min-width:240px}
td.c{white-space:nowrap;text-align:center;font-size:15px}
td.note{max-width:520px;color:var(--mut);font-size:12px}
code{font:12px ui-monospace,SFMono-Regular,Consolas,monospace;background:#f6f8fa;padding:0 3px;border-radius:3px}
a{color:#0969da;text-decoration:none}a:hover{text-decoration:underline}
.stats{display:flex;gap:22px;flex-wrap:wrap;margin:8px 0 4px}
.stats div{background:#f6f8fa;border:1px solid var(--bd);border-radius:6px;padding:6px 12px}
.wrap{overflow-x:auto}
footer{max-width:1400px;margin:0 auto;padding:10px 20px 40px;color:var(--mut);font-size:12px}
@media (max-width: 700px){
  body{font-size:16px}
  header{padding:16px 12px 6px}
  h1{font-size:20px}
  h2{font-size:18px}
  h3{font-size:16px}
  .wrap{width:100%;overflow-x:auto;-webkit-overflow-scrolling:touch}
  table{display:block;overflow-x:auto;-webkit-overflow-scrolling:touch;font-size:13px;width:100%}
  th,td{padding:6px 8px}
  th{position:static}
  td.feature{min-width:160px}
  td.note{max-width:260px}
  code{font-size:12px;word-break:break-all}
  .stats div{width:100%}
  .legend{gap:12px}
}
</style>
<style>
/* 2026-12-31 PM: 手机端可读性 */
@media (max-width: 760px) {
  body { font-size: 16px; }
  table { font-size: 13px; }
  th, td { padding: 6px 8px; }
  th { position: static; }
  table { display: block; overflow-x: auto; -webkit-overflow-scrolling: touch; }
}
</style>
</head><body>''')
    a('<header>')
    a('<h1>FTLC C++ support matrix</h1>')
    a(f'<p class="sub">ftlc {VERSION} (official x64-linux build) · generated {esc(now)} · test-based verdict: '
      '<b>✔</b> test passed · <b>✘</b> test did not pass · <b>—</b> not tested</p>')
    a('<div class="legend"><span class="ok">✔ Supported</span><span class="no">✘ Not supported</span>'
      '<span class="un">— Not tested</span></div>')
    a('<p class="sub">判定口径：只以实测行为为准 —— 测试通过=支持；测试没通过（未实现或有 bug 均算）=不支持；'
      '未测留白。语言特性与库成员页两层，来源 cppreference 特性/成员表（本地镜像 2025-02-09）与三方实测'
      '（ftlc / gcc 16.2.0 / clang 23.1.8）。</p>')
    a('<p class="sub" id="howto-recompute"><b>How to reproduce / 如何复算</b>：'
      '<code>python3 findings/2026-12-30/ftlc-campaign/tools/lang-coverage.py</code> · '
      '<code>python3 findings/2026-12-30/ftlc-campaign/tools/lib-untested.py</code> · '
      '<code>python3 findings/2026-12-30/ftlc-campaign/tools/support-matrix-html.py</code>'
      '（run from the cxx-hunt repo root）</p>')
    a('<div class="stats">')
    a(f'<div><b>Language features</b><br>{lang_ok}/{n_lang} supported · {lang_no} not supported · {lang_un} untested</div>')
    a(f'<div><b>Library member pages</b><br>{lib_ok + lib_no}/{n_lib} tested ({lib_ok} supported, {lib_no} not) · {lib_un} untested</div>')
    a(f'<div><b>ftlc version</b><br>{VERSION} official x64-linux</div>')
    a('</div>')
    a('<nav class="toc">Jump to: ')
    for std in STDS:
        a(f'<a href="#lang-{std}">Lang {STD_LABEL[std]}</a>')
    for std in STDS:
        a(f'<a href="#lib-{std}">Lib {STD_LABEL[std]}</a>')
    a('</nav></header>')

    # ---------------- language layer
    a('<div style="max-width:1400px;margin:0 auto;padding:0 20px">')
    a('<h2 id="language">C++ language features</h2>')
    for std in STDS:
        feats = lang[std]
        ok = sum(1 for f in feats if verdict_class(f['verdict']) == 'ok')
        no = sum(1 for f in feats if verdict_class(f['verdict']) == 'no')
        un = sum(1 for f in feats if verdict_class(f['verdict']) == 'untested')
        a(f'<h3 id="lang-{std}">{STD_LABEL[std]} language features <span class="sub">({len(feats)} total · ✔ {ok} · ✘ {no} · — {un} · '
          f'<a href="{STD_CPREF[std]}" target="_blank" rel="noopener">cppreference</a>)</span></h3>')
        a('<div class="wrap"><table><thead><tr><th>Feature</th><th>Proposal</th><th>FTM macro</th>'
          '<th>Result</th><th>Note / issues</th></tr></thead><tbody>')
        for f in feats:
            cls = verdict_class(f['verdict'])
            g = verdict_glyph(f['verdict'])
            a('<tr>')
            a(f'<td class="feature">{esc(f["name"])}</td>')
            a(f'<td>{papers_html(f["papers"])}</td>')
            a(f'<td>{ftm_html(f["note"])}</td>')
            a(f'<td class="c {cls}">{g} {esc(f["verdict"] or "untested")}</td>')
            note = (f['note'] or '')
            iss = issues_html(note)
            short = esc(note[:400])
            ver = '0.5.9 x64 · ' if cls != 'untested' else ''
            a(f'<td class="note">{ver}{short}{(" " + iss) if iss else ""}</td>')
            a('</tr>')
        a('</tbody></table></div>')

    # ---------------- library layer
    a('<h2 id="library">C++ library member pages</h2>')
    a('<p class="sub">cppreference member-page universe (3672 pages across C++11..C++26), joined to the campaign test rows '
      '(approximate page-name join, same normalization as tools/lib-untested.py). '
      'Untested pages appear as —.</p>')
    for std in STDS:
        so, sn, su = lib_std_stats[std]
        a(f'<h3 id="lib-{std}">{STD_LABEL[std]} library pages <span class="sub">({len(pages[std])} total · ✔ {so} · ✘ {sn} · — {su})</span></h3>')
        a('<div class="wrap"><table><thead><tr><th>Page</th><th>Title</th><th>Result</th><th>Note / issues</th></tr></thead><tbody>')
        for p, t in pages[std]:
            row = lib_row_for(librows, nk, p, t)
            tested = pk(p) in testedpks
            if not tested:
                cls = 'untested'
                vtxt = 'untested'
                note = ''
            elif row is not None:
                cls = verdict_class(row[7])
                vtxt = row[7].strip()
                note = row[8]
            else:
                cls = 'no'
                vtxt = 'not supported (tested, no row detail)'
                note = ''
            g = '✔' if cls == 'ok' else ('✘' if cls == 'no' else '—')
            a('<tr>')
            a(f'<td class="feature"><a href="https://en.cppreference.com/w/cpp/{esc(p)}" target="_blank" rel="noopener">{esc(p)}</a></td>')
            a(f'<td>{esc(t)}</td>')
            a(f'<td class="c {cls}">{g} {esc(vtxt)}</td>')
            iss = issues_html(note)
            ver = '0.5.9 x64 · ' if cls in ('ok', 'no') else ''
            a(f'<td class="note">{ver}{esc(note[:300])}{(" " + iss) if iss else ""}</td>')
            a('</tr>')
        a('</tbody></table></div>')
    a('</div>')
    a('<footer>Generated by cxx-hunt <code>tools/support-matrix-html.py</code> from the FTLC campaign corpus '
      f'(findings/2026-12-30/ftlc-campaign). Data: cppreference mirror cpp-20250209, ftlc {VERSION} official x64-linux, '
      'gcc 16.2.0, clang 23.1.8. Issues: <a href="https://github.com/rysana-os/ftlc/issues" target="_blank" rel="noopener">rysana-os/ftlc</a>.</footer>')
    a('</body></html>')
    os.makedirs(os.path.dirname(outpath), exist_ok=True)
    with open(outpath, 'w', encoding='utf-8') as f:
        f.write('\n'.join(h))
    print(f'wrote {outpath} ({os.path.getsize(outpath)} bytes)')
    print(f'lang: {lang_ok}/{n_lang} ok, {lang_no} not, {lang_un} untested')
    print(f'lib: {n_lib} pages, ok {lib_ok}, not {lib_no}, untested {lib_un}')
    print('lib per std:', {STD_LABEL[s]: lib_std_stats[s] for s in STDS})


if __name__ == '__main__':
    main()
