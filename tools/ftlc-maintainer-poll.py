#!/usr/bin/env python3
"""Poll the rysana-os/ftlc issues filed by nickhuang99 for maintainer replies / state changes.
Prints one summary block; exits 0. Usage: ftlc-maintainer-poll.py [--json]"""
import json,subprocess,urllib.parse,sys,os
tok=None
for l in open(os.path.expanduser('/home/nick/.git-credentials')):
    if 'github' in l: tok=urllib.parse.unquote(urllib.parse.urlparse(l.strip()).password)
def gh(url):
    r=subprocess.run(['curl','-s','-m','30','-H',f'Authorization: token {tok}',url],capture_output=True,text=True)
    return json.loads(r.stdout)
statef='/home/nick/workspace/_tmp/ftlc-maintainer-state.json'
state=json.load(open(statef)) if os.path.exists(statef) else {}
issues=gh('https://api.github.com/search/issues?q=repo:rysana-os/ftlc+author:nickhuang99+created:2026-12-29..2026-12-31&per_page=100')
items=sorted(issues.get('items',[]),key=lambda i:i['number'])
new=[]; summary={'total':len(items),'maintainer_replied':0,'we_need_reply':0,'closed':0,'details':[]}
for it in items:
    n=it['number']
    comments=gh(f'https://api.github.com/repos/rysana-os/ftlc/issues/{n}/comments?per_page=100')
    if not isinstance(comments,list): comments=[]
    others=[c for c in comments if c['user']['login']!='nickhuang99']
    ours=[c for c in comments if c['user']['login']=='nickhuang99']
    last_user = comments[-1]['user']['login'] if comments else None
    need_reply = bool(others) and last_user!='nickhuang99'
    if others: summary['maintainer_replied']+=1
    if need_reply: summary['we_need_reply']+=1
    if it['state']!='open': summary['closed']+=1
    seen=state.get(str(n),{})
    for c in others:
        if str(c['id']) not in seen.get('comments',{}):
            new.append((n,c['user']['login'],c['body'][:400],c['id']))
    if seen.get('state')!=it['state'] or seen.get('labels')!=[l['name'] for l in it['labels']]:
        if seen: new.append((n,'STATE',f"{seen.get('state')}->{it['state']} labels {seen.get('labels')}->{[l['name'] for l in it['labels']]}",''))
    state[str(n)]={'state':it['state'],'labels':[l['name'] for l in it['labels']],'assignee':(it.get('assignee') or {}).get('login'),
                   'comments':{str(c['id']):c['user']['login'] for c in comments}}
    summary['details'].append((n,it['state'],[l['name'] for l in it['labels']],len(comments),len(others),need_reply))
json.dump(state,open(statef,'w'))
if '--json' in sys.argv:
    print(json.dumps(summary,indent=1)); sys.exit(0)
print(f"FTLC maintainer poll: {summary['total']} issues | maintainer_replied={summary['maintainer_replied']} | need_our_reply={summary['we_need_reply']} | closed={summary['closed']}")
for n,u,b,cid in new:
    print(f"  NEW #{n} {u}: {b[:300]!r}")
if not new: print("  (no new maintainer comment / state change since last poll)")
