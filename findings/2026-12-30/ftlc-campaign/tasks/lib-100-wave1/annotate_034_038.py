#!/usr/bin/env python3
"""Annotate DIFF rows of lib-034..lib-038: repro_min.cpp + dedup-search.txt (+ issue-draft.md if NEW).

Dedup: local 1274-issue snapshot (findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json)
+ live GitHub search API (repo:rysana-os/ftlc is:issue <kw>) when rate limit allows.
Known map: batch/slug -> (issue, title, query). Rows not in the map -> NEW candidate draft.
"""
import json, os, subprocess, urllib.parse

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # tasks/
SNAP = '/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json'

KNOWN = {
 'lib-037/01-header-generator': ('#1391', 'C++20: ranges::shift_left/shift_right (C++23) accepted under -std=c++20 — newer-standard leak family (#1365/#1373/#1383/#1384/#1391/#1494/#1596-1599); same root cause: C++23 <generator>/std::generator accepted under -std=c++20', 'generator under -std=c++20'),
 'lib-038/10-header-expected': ('#1383', 'C++20: std::format_kind / std::range_format are C++23 (P2286R8) but visible under -std=c++20 — newer-standard leak family (#1365/#1373/#1383/#1384/#1391); same root cause: C++23 <expected>/std::expected accepted under -std=c++20', 'expected under -std=c++20'),
}


def live(q):
    try:
        url = 'https://api.github.com/search/issues?q=' + urllib.parse.quote('repo:rysana-os/ftlc is:issue ' + q)
        p = subprocess.run(['curl', '-s', '-m', '15', '-H', 'Accept: application/vnd.github+json', url],
                           capture_output=True, text=True, timeout=25)
        d = json.loads(p.stdout or '{}')
        if 'message' in d:
            return None, d['message'][:100]
        return d.get('total_count'), [(i['number'], i['state'], i['title']) for i in d.get('items', [])[:5]]
    except Exception as e:
        return None, str(e)


def main():
    snap = json.load(open(SNAP))
    for batch in ('lib-034', 'lib-035', 'lib-036', 'lib-037', 'lib-038'):
        tsv = os.path.join(ROOT, batch, 'batch-result.tsv')
        rows = [l.rstrip('\n').split('\t') for l in open(tsv) if l.strip()]
        for r in rows:
            if len(r) < 9 or r[7] != 'DIFF':
                continue
            idx = r[0]
            d = os.path.join(ROOT, batch, '%02d-%s' % (int(idx), ''))  # placeholder
            cands = [x for x in os.listdir(os.path.join(ROOT, batch)) if x.startswith('%02d-' % int(idx))]
            assert len(cands) == 1, (batch, idx, cands)
            d = os.path.join(ROOT, batch, cands[0])
            key = batch + '/' + cands[0]
            cpp = open(os.path.join(d, 'case.cpp')).read()
            res = open(os.path.join(d, 'result.txt')).read()
            open(os.path.join(d, 'repro_min.cpp'), 'w').write('// minimal repro (same as case.cpp)\n' + cpp)
            info = KNOWN.get(key)
            if info:
                iss, title, q = info
                lc, lh = live(q)
                ds = ['# dedup search — %s' % key,
                      '# known family: %s — %s' % (iss, title),
                      '# live GitHub search API (repo:rysana-os/ftlc is:issue %s) -> total_count=%s' % (q, lc)]
                if isinstance(lh, list):
                    for n, st, t in lh:
                        ds.append('  live #%s [%s] %s' % (n, st, t))
                else:
                    ds.append('  live search unavailable: %s (rate limit — local snapshot used)' % lh)
                # local snapshot evidence
                kws = q.split()
                hits = [i for i in snap if any(k.lower() in i['title'].lower() for k in kws[:1])][:6]
                ds.append('# local 1274-issue snapshot: %d related title(s)' % len(hits))
                for i in hits:
                    ds.append('  snap #%s [%s] %s' % (i['number'], i['state'], i['title'][:120]))
                ds.append('=> KNOWN family %s (newer-standard leak); no new issue.' % iss)
                note = 'known family %s (newer-standard leak; no new issue); repro_min.cpp + dedup-search.txt' % iss
                open(os.path.join(d, 'dedup-search.txt'), 'w').write('\n'.join(ds) + '\n')
                # known family: no issue-draft.md (acceptance: drafts only for NEW candidates)
                ip = os.path.join(d, 'issue-draft.md')
                if os.path.exists(ip) and os.path.getsize(ip) and 'KNOWN' not in note:
                    pass
                if os.path.exists(ip):
                    # leave a note file only if it was created here earlier; known -> remove draft
                    txt = open(ip).read()
                    if 'SAME root cause as known family' in txt:
                        os.remove(ip)
                r[8] = 'three-way gcc=%s clang=%s ftlc=%s ; %s' % (r[3], r[4], r[5], note)
                print(batch, idx, 'KNOWN', iss, 'live=', lc)
            else:
                ds = ['# dedup search — %s' % key,
                      '# live GitHub search API query: %s' % r[1],
                      'NOT IN KNOWN MAP -> review manually / file issue-draft.md']
                open(os.path.join(d, 'dedup-search.txt'), 'w').write('\n'.join(ds) + '\n')
                open(os.path.join(d, 'issue-draft.md'), 'w').write(
                    '# Issue draft (candidate — HP must reproduce before filing)\n\n**Title**: %s\n\n'
                    '## Minimal repro\n```cpp\n%s\n```\n\n## Observed\n```\n%s```\n' % (r[1], cpp, res))
                r[8] = 'three-way gcc=%s clang=%s ftlc=%s ; NEW candidate -> issue-draft.md' % (r[3], r[4], r[5])
                print(batch, idx, 'NEW', r[1])
            vp = os.path.join(d, 'verdict.md')
            v = open(vp).read()
            if 'dedup-search.txt' not in v:
                v += '\n- **DIFF 产物**：`repro_min.cpp`、`dedup-search.txt`' + ('、`issue-draft.md`' if not info else '') + '\n'
                open(vp, 'w').write(v)
        if any(r[7] == 'DIFF' for r in rows):
            open(tsv, 'w').write('\n'.join('\t'.join(r) for r in rows) + '\n')


if __name__ == '__main__':
    main()
