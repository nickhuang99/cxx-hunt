#!/bin/bash
# FTLC upstream commit watcher: git ls-remote (no API quota); appends to a state file on change.
set -u
STATE=/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/upstream-head.txt
LOG=/home/nick/.gopi/ftlc-upstream-watch.log
NEW=$(timeout 30 git ls-remote https://github.com/rysana-os/ftlc HEAD 2>/dev/null | awk '{print $1}')
[ -z "$NEW" ] && { echo "$(date -Is) ls-remote failed" >> $LOG; exit 0; }
OLD=$(tail -1 "$STATE" 2>/dev/null | awk '{print $1}')
if [ "$NEW" != "$OLD" ]; then
  echo "$NEW $(date -Is)" >> "$STATE"
  # only rebuild + rerun when the version (2nd field of the previous entry) actually changes; same-version
  # commits just get recorded above (avoids a suite rerun every 30 min)
  echo "$(date -Is) CHANGED $OLD -> $NEW" >> $LOG
  # version update -> full suite rerun (one-shot, synchronous; writes run-<ver>.tsv)
  /home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/suite/run-on-upstream-change.sh >> "$LOG" 2>&1
fi
