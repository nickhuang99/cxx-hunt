# FTLC issue backfill: godbolt cross-compiler confirmation comments (2026-12-30)

47 comments posted (one per issue except #1262 which PM posted earlier, comment id 8205877698, https://godbolt.org/z/GvKsd5soo).
Verification: each shortlink resolves via https://godbolt.org/api/shortlinkinfo/<id> with the expected source; each link was compiled on the API for g162 and clang2318 BEFORE posting, and the observed GCC/Clang result matches the issue's Expected/Got. #1239/#1251 use the `gnuexp` library for std::stacktrace; #1210/#1226 are compile-only (-fsyntax-only) links.

| issue | godbolt short link | comment id |
|---|---|---|
| 1180 | https://godbolt.org/z/8avG977cK | 8206136435 |
| 1181 | https://godbolt.org/z/a1n6dWW83 | 8206137494 |
| 1191 | https://godbolt.org/z/49YEM7nd4 | 8206138442 |
| 1202 | https://godbolt.org/z/xr354efze | 8206139392 |
| 1203 | https://godbolt.org/z/nEdWa1naT | 8206140403 |
| 1204 | https://godbolt.org/z/qfGYcqeT1 | 8206141448 |
| 1210 | https://godbolt.org/z/4b73h77ef | 8206142431 |
| 1211 | https://godbolt.org/z/qdn63Kfbf | 8206143547 |
| 1212 | https://godbolt.org/z/e4caTfdoP | 8206144570 |
| 1214 | https://godbolt.org/z/hbvPzdbYf | 8206145627 |
| 1215 | https://godbolt.org/z/EjcYE7s7E | 8206146602 |
| 1216 | https://godbolt.org/z/4oe8oTYxq | 8206147706 |
| 1217 | https://godbolt.org/z/YPds1EfY9 | 8206148780 |
| 1218 | https://godbolt.org/z/KfGeaKjjn | 8206150922 |
| 1219 | https://godbolt.org/z/1q7zPjdcc | 8206151986 |
| 1220 | https://godbolt.org/z/1rEE3dbTd | 8206153021 |
| 1221 | https://godbolt.org/z/TKGzh74Y6 | 8206154100 |
| 1223 | https://godbolt.org/z/K7vqGaeKG | 8206155085 |
| 1224 | https://godbolt.org/z/oGv3bG67e | 8206156235 |
| 1225 | https://godbolt.org/z/KW3bTvcqn | 8206157278 |
| 1226 | https://godbolt.org/z/7c436ofWT | 8206158762 |
| 1227 | https://godbolt.org/z/9d119jrxh | 8206159867 |
| 1228 | https://godbolt.org/z/8b5M7rfM9 | 8206161093 |
| 1233 | https://godbolt.org/z/aP3r9bEhc | 8206162193 |
| 1234 | https://godbolt.org/z/s1fTr64df | 8206163243 |
| 1235 | https://godbolt.org/z/fns6h4aKb | 8206164289 |
| 1236 | https://godbolt.org/z/4Ga8o3dzv | 8206165385 |
| 1237 | https://godbolt.org/z/xrYeP11We | 8206166694 |
| 1238 | https://godbolt.org/z/a436o5sE7 | 8206167814 |
| 1239 | https://godbolt.org/z/16GedrEos | 8206168889 |
| 1242 | https://godbolt.org/z/r8bjor6sT | 8206169974 |
| 1243 | https://godbolt.org/z/osT17d4s5 | 8206171027 |
| 1244 | https://godbolt.org/z/Yoebs6evb | 8206172251 |
| 1245 | https://godbolt.org/z/WGcnWYcaW | 8206173307 |
| 1246 | https://godbolt.org/z/b6Mscxx5M | 8206174303 |
| 1248 | https://godbolt.org/z/cKf3M7b7a | 8206175653 |
| 1249 | https://godbolt.org/z/dEscKxvco | 8206176714 |
| 1250 | https://godbolt.org/z/dKPjzEe3G | 8206177802 |
| 1251 | https://godbolt.org/z/ccPjK9ovG | 8206178802 |
| 1252 | https://godbolt.org/z/e8Gqcq3jx | 8206179937 |
| 1253 | https://godbolt.org/z/cjGWEdWY4 | 8206180972 |
| 1254 | https://godbolt.org/z/b6ahzfaKs | 8206181964 |
| 1256 | https://godbolt.org/z/hb7h99zW4 | 8206182927 |
| 1257 | https://godbolt.org/z/ErYq9jan1 | 8206183960 |
| 1258 | https://godbolt.org/z/8YePMbs3T | 8206185016 |
| 1261 | https://godbolt.org/z/c8Wbohz84 | 8206186073 |
| 1263 | https://godbolt.org/z/oqeMso5qP | 8206187114 |

Dedup backfill (10 issues had no Dedup section; comments added 2026-12-30):
- #1180 comment id 8206141220
- #1181 comment id 8206147520
- #1191 comment id 8206152315
- #1202 comment id 8206157009
- #1203 comment id 8206161869
- #1204 comment id 8206166315
- #1211 comment id 8206170709
- #1212 comment id 8206175112
- #1252 comment id 8206179733
- #1253 comment id 8206184388
