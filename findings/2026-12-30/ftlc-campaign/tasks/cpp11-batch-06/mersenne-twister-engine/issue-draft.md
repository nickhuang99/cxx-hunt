# issue-draft — known #1080 item 1: narrow mersenne_twister_engine out of range

状态：**known #1080，不新开 issue**（HP 复核用）

## 最小复现
`probe_narrow.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`mersenne_twister_engine<unsigned short, 8,3,2,3,0xb8,3,0xff,2,0xb8,3,0xe0,1,13>`：gcc==clang 输出 `max=255 130 108 185 3 58`，ftlc 输出 `max=65535 63611 64862 33047 64867 33754`（超出 [0,2^w-1]，[rand.eng.mers]/4,6）。
与 open issue #1080 item 1 一致 → **不新开 issue**。
