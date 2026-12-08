#!/usr/bin/env python3
"""生成一个等价于 LLVM 自己 `bin/llvm-lit` 的 wrapper（带 config_map）。

为什么必须要有它：直接把 `<llvm-src>/utils/lit/lit.py` 指向 build 目录跑，
lit 在**源目录**里找 `lit.site.cfg.py`。而我们的 site cfg 生成在 build 目录，
于是 `clang/test/Unit/lit.cfg.py` 被当成"没有 site cfg 的独立套件"直接加载，
第一行 `config.clang_obj_root` 就抛
  AttributeError: 'TestingConfig' object has no attribute 'clang_obj_root'
（本轮实测，见全量日志第 9-14 行）。

LLVM 的解决办法是 llvm-lit 里的 `config_map`：把 **源** cfg 路径映射到 **build**
的 site cfg 路径（AddLLVM.cmake 的 configure_lit_site_cfg 就是干这个的）。
本脚本照抄这个机制，不发明新东西。

用法：
  tools/gen-llvm-lit.py --out /path/to/tools/llvm-lit \
      --llvm-src /mnt/sda2/clangdev/src/llvm-20.1.8.src \
      --clang-src /mnt/sda2/clangdev/src/clang-20.1.8.src \
      --clang-test-site /mnt/sda2/clangdev/build/clang-20.1.8-lit/tools/clang/test
"""

import argparse
import os

TEMPLATE = '''#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# 由 cxx-hunt tools/gen-llvm-lit.py 生成，等价于 LLVM 自己的 bin/llvm-lit。

import os
import sys

config_map = {}

def map_config(source_dir, site_config):
    global config_map
    source_dir = os.path.abspath(source_dir)
    source_dir = os.path.normcase(source_dir)
    site_config = os.path.normpath(site_config)
    config_map[source_dir] = site_config

builtin_parameters = { 'build_mode' : '.' }

{MAPS}

builtin_parameters['config_map'] = config_map

llvm_source_root = {LLVM_SRC!r}
sys.path.insert(0, os.path.join(llvm_source_root, 'utils', 'lit'))

if __name__=='__main__':
    from lit.main import main
    main(builtin_parameters)
'''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True, help="输出的 llvm-lit 路径")
    ap.add_argument("--llvm-src", required=True, help="llvm 源码树（提供 utils/lit）")
    ap.add_argument("--clang-src", required=True, help="clang 源码树")
    ap.add_argument("--clang-test-site", required=True,
                    help="build 里的 tools/clang/test 目录（含生成的 lit.site.cfg.py）")
    args = ap.parse_args()

    clang_src = os.path.abspath(args.clang_src)
    site = os.path.abspath(args.clang_test_site)
    llvm_src = os.path.abspath(args.llvm_src)

    maps = []
    for rel_cfg, rel_site in (
        ("test/lit.cfg.py", "lit.site.cfg.py"),
        ("test/Unit/lit.cfg.py", os.path.join("Unit", "lit.site.cfg.py")),
    ):
        src_cfg = os.path.join(clang_src, rel_cfg)
        site_cfg = os.path.join(site, rel_site)
        if not os.path.exists(site_cfg):
            raise SystemExit("缺 site cfg：%s（先跑 tools/gen-lit-site-cfg.py）" % site_cfg)
        maps.append("map_config(%r, %r)" % (src_cfg, site_cfg))

    text = TEMPLATE.replace("{MAPS}", "\n".join(maps)).replace(
        "{LLVM_SRC!r}", repr(llvm_src))

    with open(args.out, "w", encoding="utf-8") as f:
        f.write(text)
    os.chmod(args.out, 0o755)
    print(args.out)


if __name__ == "__main__":
    main()
