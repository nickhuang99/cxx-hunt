#!/usr/bin/env python3
"""create_issue.py — file a GitHub issue on rysana-os/ftlc from a title + body file.
Uses the GitHub token in ~/.git-credentials (nickhuang99). Prints the issue number and URL.
"""
import json, subprocess, sys, urllib.parse

def token():
    for l in open('/home/nick/.git-credentials'):
        if 'github' in l:
            u = urllib.parse.urlparse(l.strip())
            return urllib.parse.unquote(u.password)
    raise SystemExit("no github token")

def main():
    if len(sys.argv) < 3:
        raise SystemExit("usage: create_issue.py <title> <bodyfile>")
    title, bodyfile = sys.argv[1], sys.argv[2]
    body = open(bodyfile).read()
    payload = json.dumps({"title": title, "body": body})
    r = subprocess.run(['curl','-s','-m','30','-X','POST',
        '-H', f'Authorization: token {token()}',
        '-H','Accept: application/vnd.github+json',
        '-d', payload,
        'https://api.github.com/repos/rysana-os/ftlc/issues'], capture_output=True, text=True)
    try:
        d = json.loads(r.stdout)
    except Exception:
        print(r.stdout[:500]); raise SystemExit(1)
    if 'number' in d:
        print(d['number'], d['html_url'])
    else:
        print(json.dumps(d)[:500]); raise SystemExit(1)

if __name__ == '__main__':
    main()
