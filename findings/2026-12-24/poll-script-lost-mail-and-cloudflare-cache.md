# 2026-12-24 — why the operator saw no cppreference update, and one mail really lost

## 1. Page looked old: Cloudflare edge cache HIT
Measured now (HTTP GET, no cache-bust):
- /w/cpp/string/basic_string/stof → cf-cache-status: HIT, age 10659s,
  Last-Modified Sun, 20 Dec 2026 00:29:31 GMT (old) — no 0x1.8p1
- same URL + ?cb=<epoch>   → cf-cache-status: MISS, Last-Modified Wed, 23 Dec 2026 22:56:19 GMT (= revid 192631), new text present
- bad_expected_access: HIT Dec 19 / MISS Dec 23 22:42 (read_file present)
- make_exception_ptr:   HIT old / MISS Dec 23 22:50 (report_error present)
MediaWiki action=parse returns revid 192631 / 192627 / 192629 → edits are stored; only the CDN copy is stale.
⇒ Ctrl+F5 or ?v=1 shows the new example. Nothing to re-edit.

## 2. One operator mail really was lost by the 163 poll script
uid 1797905164 (Date 2026-12-23 22:20:36Z, "Re: cppreference 全部 example 链接汇总（34页）",
body: "这个问题你为什么没有去给我回答呢？" + the link-in-example suggestion) never appears in
gopi-163-poll-hp.log nor in the session inbox.
Root cause: 163's UID order is not Date order — uid 1797905164 (Date 22:20:36) sits BELOW
uid 1797905163 (Date 22:24:02); the scan walks UID descending and `break`s at the first
`dt <= since`, so 163 (22:24:02) breaks the loop before 164 is seen.
Fix applied to /home/nick/.gopi/gopi-163-poll.py (backup .bak-before-date-scan-fix-20261224):
- timeline key changed from Date header → IMAP INTERNALDATE (delivery time, strictly
  monotonic with UID: measured 22:14:24 … 22:24:08, 22:35:51, … 00:00:11, no inversion)
- the `break` on `dt <= since` turned into `continue` so the whole probe window is scanned
- dry-run after patch: "no new mail (timeline 2026-12-24T00:00:06Z )", rc 0.

## 3. Follow-up: host-specific cache + upstream rewrite
- Operator screenshot showed the OLD example (revid 192266) on en.cppreference.com.
  Measured: en.cppreference.com/w/cpp/string/basic_string/stof → cf-cache-status HIT,
  age ~11805s, Last-Modified Sun 20 Dec; ?cb= → MISS new. Meanwhile cppreference.com (no en.)
  → HIT with Last-Modified Thu 24 Dec 00:25:47, NEW content. The two hostnames have
  separate Cloudflare caches; en. is stale. action=purge posted (MediaWiki-level only).
- make_exception_ptr was REWRITTEN upstream by Cubbi, revid 192670 (2026-12-24T00:13:03Z):
  "let's focus more on make_exception_ptr's raison d'etre" — new example uses
  promise::set_exception(make_exception_ptr(runtime_error)) + future.get rethrow across threads.
  Our report_error version is superseded by the maintainer's edit.
