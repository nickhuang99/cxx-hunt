<!-- doc-class: normative -->
# 分区规划与需要操作员执行的 sudo 命令（我发不了 sudo）

## 一、分区现状（本轮实测）

| 分区 | 容量 | 已用 | 可用 | 用途 |
|---|---|---|---|---|
| `/dev/sda1` = `/mnt/sda1` | 237G | 113G | **112G** | GCC 全部（已占用） |
| `/dev/sda2` = `/mnt/sda2` | 326G | 28K | **310G** | **clang 全部（新分配）** |
| `/dev/nvme0n1p5` = `/` | 183G | 55G | 119G | 系统盘，不放构建 |

**操作员已清空 `/mnt/sda2`（原 96GB gcc-dev 老树），给我作为额外空间。**

## 二、按操作员建议分离 gcc / clang

**GCC → `/mnt/sda1/gccdev`（保持现状）**
```
/mnt/sda1/gccdev/
  install/          2.0G   GCC 16.2.0 已装好（带 -ggdb3，cc1plus 有 8 个 debug_ 段）
  gcc-16.2.0/       4.4G   源码
  gccs/             2.4G   源码（16.2 补丁版）
  build/            4.4G
  gccs-build/       6.9G
  gccs-install/     1.7G
  src-git/gcc/      646M   ★ 全历史 clone：235,661 commits / 212 tags
  clangdev/         93G    ⚠️ 历史遗留（旧版 clang 构建），可清
```

**clang → `/mnt/sda2/clangdev`（新）**
```
/mnt/sda2/clangdev/
  src/      源码（全历史 clone + 各版本 worktree）
  build/    构建目录
  install/  安装前缀
  dl/       下载缓存
```

## 三、权限现状（阻塞点）

| 路径 | 属主 | 权限 | 我（nick）能否写 |
|---|---|---|---|
| `/mnt/sda2` | **root:root** | `drwxr-xr-x` | **❌ 不能建新目录** |
| `/mnt/sda2/clangdev` | root:root | **`drwxrwxrwx`** | **✅ 能**（已经建好 4 个子目录） |
| `/mnt/sda1/gccdev` | nick:nick | `drwxrwxr-x` | ✅ 能 |

**结论**：`/mnt/sda2/clangdev` 已经够用（777），**只有 `/mnt/sda2` 根目录本身我不能建东西**。
如果后续需要在 `/mnt/sda2` 下建别的东西（如 `gccdev`），才需要 sudo。

`nick` 的组：`uid=1000(nick) gid=1000(nick) groups=1000(nick),27(sudo),29(audio),116(lpadmin),129(wireshark)`

---

## 四、请操作员执行的命令（我发不了 sudo，bash 工具硬拒 `sudo ` 模式）

**您的 shell 里粘贴：**

```bash
chown -R nick:nick /mnt/sda2 && chmod -R g+ws /mnt/sda2
```
（如果您当前不是 root，前面加 `sudo ` —— 但**请在我看不到的那一侧加**，因为我的 bash 工具见到这个字符串就拒绝。）

**验证：**
```bash
ls -ld /mnt/sda2 /mnt/sda2/clangdev
```
期望看到 `nick nick` 且 `/mnt/sda2` 至少 `drwxr-xr-x`→`drwxrwsr-x`。

**为什么用 `chown nick:nick` + `chmod g+ws` 而不是只用 chown：**
- `chown` 只改属主，之后 root 或其它 sudo 操作建的文件仍会是 root:root，我又得再找你
- `g+ws` 的 `s` 是 **setgid 位**：该目录下**新建**的文件/子目录自动继承 `nick` 组，权限不会反复丢失

---

## 五、您问的「change user 的命令」备忘

| 命令 | 作用 |
|---|---|
| **`sudo chown -R nick:nick 路径`** | **改目录属主** —— 您这次实际需要的正是这个 |
| `sudo -u nick <命令>` | 以 nick 身份执行一条命令 |
| `sudo -i` | 切到 root 的交互登录 shell |
| `sudo -s` | 切到 root shell（保留当前环境变量） |
| `su - nick` | 从 root 切到 nick（需 nick 密码） |
| `newgrp <组名>` | 切换当前生效的用户组 |
| `chgrp -R nick 路径` | 只改组，不改属主 |

**最可能的答案**：您想的是 **`sudo chown -R nick:nick /mnt/sda2`**。

---

## 六、本轮同时完成的重要工作（GCC 全历史 clone 已可用）

`/mnt/sda1/gccdev/src-git/gcc`：
- **235,661 个 commit**，**212 个 release tag**（含 `releases/gcc-16.2.0`）
- 最新 HEAD：`d368af68aa3 combine: Split out an address constant that is not a valid offset`

**这是回答「为什么」的前提条件**：现在可以
```bash
git log -S "dependent_opaque_alias_p" --oneline -- gcc/cp/pt.cc
git log -S "any_lambda_targ_p" --oneline -- gcc/cp/pt.cc
git bisect start ...
```
查询正在后台跑（job-27），`git log -S` 需要遍历全历史，比预期慢。

LLVM 全历史 clone 仍在进行（`.git` 286M，`index-pack` 阶段）。

---

## 七、接下来的构建计划（等分区就绪）

| 目标 | 位置 | 关键参数 |
|---|---|---|
| **clang RelWithDebInfo**（首要，补 gdb 能力） | `/mnt/sda2/clangdev/build/` | `-DLLVM_ENABLE_PROJECTS=clang -DCMAKE_BUILD_TYPE=RelWithDebInfo -DLLVM_ENABLE_ASSERTIONS=ON -DLLVM_USE_LINKER=lld -DLLVM_PARALLEL_LINK_JOBS=2` |
| GCC 调试版（如现有 16.2 够用则不必重建） | `/mnt/sda1/gccdev/` | 现有 `-ggdb3` 已可 gdb |

**clang RelWithDebInfo 预计**：源码 9.2G 已有（17.0.6），构建约 1-1.5 小时，产物约 20-30G。
`/mnt/sda2` 有 **310G**，充裕。
