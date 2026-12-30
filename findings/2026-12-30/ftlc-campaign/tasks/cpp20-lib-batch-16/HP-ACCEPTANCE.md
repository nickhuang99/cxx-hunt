# HP 验收 · cpp20-lib-batch-16（task 01a2c5e9-d641-79e9-8fc2-aa952780f2c8，C++20 io 20 成员）

- 20 成员：16 支持 + 2 DIFF + 2 ftlc-unsupported（P2867R2）
- DIFF 归属（API 现查：flush_emit → #827 open；syncbuf emit → #827 open）：
  - 03-flush_emit（min_flush_emit_sentry.cpp，badbit 后仍 emit，[ostream.manip]/12）→ known **#827** 家族，在 #827 留评论 8214970442（godbolt 81r6dGvYh）不重提
  - 19-basic_syncbuf-emit（min_emit_loses_buffer.cpp，失败后清空缓冲，[syncstream.syncbuf.members]/3）→ 同 #827 评论（godbolt Es6cMcxqM）
- 结论：worker 交付真实；0 新 issue（2 条归 #827 家族并留证）。
