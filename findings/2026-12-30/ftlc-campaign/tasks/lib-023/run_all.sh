#!/usr/bin/env bash
# lib-023: re-run the three-way matrix and regenerate result/cmd/verdict/batch-result.tsv
set -eu
cd "$(dirname "$0")"
python3 run_batch.py "$@"
