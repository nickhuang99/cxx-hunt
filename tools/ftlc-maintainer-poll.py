#!/usr/bin/env python3
"""FTLC maintainer reply watcher — NOTIFICATION-DRIVEN, light on the API.

Design (2026-12-30, per nick: rely on GitHub notifications, do not poll 48 issues' comments):
  1. GET /notifications?all=false&per_page=50 with If-None-Match: <etag>  -> 304 is FREE (not counted
     against the core rate limit); a fresh 200 costs exactly 1 request.
  2. Keep only items whose repository is rysana-os/ftlc and reason in
     {comment, mention, assigned, state_change, author, team_mention, subscribed}.
     (The repo is watched via PUT /repos/rysana-os/ftlc/subscription, so new comments/state changes
     produce notifications.)
  3. When a relevant notification is NEW (thread id not in the state file), fetch its thread's
     comments (1 request) to show the maintainer's text, then leave it unread/MARKED only if asked.
  4. On nothing new: one line "no new".  Requests per run: 1 (the 304) — vs 49 before.
Usage: ftlc-maintainer-poll.py [--json] [--force-full]   (--force-full also runs the old 48-comment audit)
"""
import json,subprocess,urllib.parse,sys,os
TOKEN=None
for l in open(os.path.expanduser('/home/nick/.git-credentials')):
    if 'github' in l: TOKEN=urllib.parse.unquote(urllib.parse.urlparse(l.strip()).password)
STATE='/home/nick/workspace/_tmp/ftlc-maintainer-state.json'
state=json.load(open(STATE)) if os.path.exists(STATE) else {}
etag=state.get('etag'); seen_threads=state.get('threads',{})
REASONS={'comment','mention','assigned','state_change','author','team_mention','subscribed'}
def curl(url,extra=[]):
    r=subprocess.run(['curl','-s','-m','40','-H',f'Authorization: token {TOKEN}','-H','Accept: application/vnd.github+json']+extra+[url],capture_output=True,text=True)
    return r.stdout
def gh(url):
    out=curl(url)
    try: return json.loads(out)
    except Exception: return {'_error':out[:200]}
def main():
    global etag
    # 1. notifications with ETag
    r=subprocess.run(['curl','-s','-i','-m','40','-H',f'Authorization: token {TOKEN}','-H','Accept: application/vnd.github+json']+(['-H','If-None-Match: '+etag] if etag else [])+['https://api.github.com/notifications?all=false&per_page=50'],capture_output=True,text=True)
    raw=r.stdout
    sep='\r\n\r\n' if '\r\n\r\n' in raw else '\n\n'
    head,_,body=raw.partition(sep)
    status=head.splitlines()[0] if head else ''
    new_etag=None
    for l in head.splitlines():
        if l.lower().startswith('etag:'): new_etag=l.split(':',1)[1].strip()
    if '304' in status:
        print("FTLC maintainer notifications: no new (304, 0 rate-limit cost, 1 request)")
        if new_etag: etag=new_etag
        state['etag']=etag; state['threads']=seen_threads; json.dump(state,open(STATE,'w')); return
    d=json.loads(body) if body.strip() else []
    if new_etag: etag=new_etag
    rel=[x for x in d if x.get('repository',{}).get('full_name')=='rysana-os/ftlc' and x.get('reason') in REASONS]
    fresh=[]
    for x in rel:
        tid=str(x['id'])
        if tid not in seen_threads:
            fresh.append(x); seen_threads[tid]={'repo':x['repository']['full_name'],'reason':x['reason'],'title':x['subject'].get('title'),'url':x.get('subject',{}).get('url')}
    print(f"FTLC maintainer notifications: {len(rel)} relevant rysana-os/ftlc (of {len(d)} total unread), {len(fresh)} new since last run")
    for x in fresh:
        print(f"  NEW thread {x['id']} reason={x['reason']} title={x['subject'].get('title','')[:90]}")
        # fetch latest comment url if available
        if x.get('subject',{}).get('latest_comment_url'):
            c=gh(x['subject']['latest_comment_url'])
            if isinstance(c,dict) and c.get('body'):
                print(f"    by {c.get('user',{}).get('login')}: {c['body'][:500]!r}")
    state['etag']=etag; state['threads']=seen_threads; json.dump(state,open(STATE,'w'))
    if '--force-full' in sys.argv:
        # optional heavy audit: the old per-issue comments pull (48 requests) — only on demand
        for n in [1180,1181,1191,1202,1203,1204]+list(range(1210,1264)):
            c=gh(f'https://api.github.com/repos/rysana-os/ftlc/issues/{n}/comments?per_page=100')
            if isinstance(c,list) and any(x['user']['login']!='nickhuang99' for x in c):
                print(f"  #{n} has non-self comments: {[(x['user']['login'],x['body'][:120]) for x in c if x['user']['login']!='nickhuang99']}")
main()
