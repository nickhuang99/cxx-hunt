// godbolt-local — a local godbolt-like compiler explorer for this machine's
// own source-built compilers (GCC 11.4/14.4/15.3/16.2 + clang 13..23).
//
// Zero external dependencies (stdlib only). Listens on 0.0.0.0 so the
// operator can open it from another machine on the LAN.
//
// Endpoints:
//
//	GET  /            -> single-page UI (editor + compiler dropdown + matrix tab)
//	POST /run         -> {code, compiler, std, mode} => compile (and optionally run)
//	GET  /api/matrix  -> parsed official support matrices (feature search)
//	GET  /api/compilers -> list of registered compilers
//	GET  /healthz     -> ok
package main

import (
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"html"
	"io"
	"net/http"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"sort"
	"strings"
	"time"
)

// ── compiler registry (from tools/compilers.sh, verified on disk) ────────
type Compiler struct {
	Label string `json:"label"` // what the dropdown shows
	Path  string `json:"path"`  // absolute path to the C++ driver
	Kind  string `json:"kind"`  // gcc | clang
	Ver   string `json:"ver"`
}

const (
	ccIncGCC11 = "-isystem|/usr/include/c++/11"
	ccIncArch  = "-isystem|/usr/include/x86_64-linux-gnu/c++/11"
	ccLibGCC11 = "-L/usr/lib/gcc/x86_64-linux-gnu/11"
)

// 15 entries, exactly PROJECT.md's "All 15 compiler binaries" inventory
// (verified 2026-12-11, re-verified on disk 2026-12-15).
var (
	sandboxOn       = true
	sandboxWorkRoot = "/home/nick/godbolt-work"
)

var compilers = []Compiler{
	{Ver: "11.4.0", Path: "/usr/bin/g++-11", Kind: "gcc", Label: "gcc 11.4.0 (system)"},
	{Ver: "14.4.0", Path: "/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++", Kind: "gcc", Label: "gcc 14.4.0 (source build)"},
	{Ver: "15.3.0", Path: "/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++", Kind: "gcc", Label: "gcc 15.3.0 (source build)"},
	{Ver: "16.2.0", Path: "/mnt/sda1/gccdev/install/bin/g++", Kind: "gcc", Label: "gcc 16.2.0 (source build)"},
	{Ver: "13.0.1", Path: "/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/clang++", Kind: "clang", Label: "clang 13.0.1 (source build, assertions ON)"},
	{Ver: "14.0.6", Path: "/mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++", Kind: "clang", Label: "clang 14.0.6 (source build)"},
	{Ver: "15.0.7", Path: "/mnt/sda1/gccdev/clangdev/install/clang-15.0.7/bin/clang++", Kind: "clang", Label: "clang 15.0.7 (source build)"},
	{Ver: "16.0.6", Path: "/mnt/sda1/gccdev/clangdev/install/clang-16.0.6/bin/clang++", Kind: "clang", Label: "clang 16.0.6 (source build)"},
	{Ver: "17.0.6", Path: "/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++", Kind: "clang", Label: "clang 17.0.6 (source build)"},
	{Ver: "20.1.8", Path: "/mnt/sda2/clangdev/build/clang-20.1.8-full/bin/clang++", Kind: "clang", Label: "clang 20.1.8 (source build, assertions ON)"},
	{Ver: "21.1.8", Path: "/mnt/sda2/clangdev/build/clang-21.1.8-full/bin/clang++", Kind: "clang", Label: "clang 21.1.8 (source build, assertions ON)"},
	{Ver: "22.1.8", Path: "/mnt/sda2/clangdev/build/clang-22.1.8/bin/clang++", Kind: "clang", Label: "clang 22.1.8 (source build, assertions ON)"},
	{Ver: "23.1.7", Path: "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23", Kind: "clang", Label: "clang 23.1.7 (source build, assertions ON, pristine)"},
	{Ver: "0.5.5", Path: "/mnt/sda2/clangdev/ftlc/bin/ftlc", Kind: "ftlc", Label: "ftlc 0.5.5 (x64-linux, 2026-12-30)"},
}

// ── run request/response ─────────────────────────────────────────────────
type runReq struct {
	Code     string `json:"code"`
	Compiler string `json:"compiler"` // label or ver
	Std      string `json:"std"`      // e.g. c++20
	Mode     string `json:"mode"`     // compile | run
	Extra    string `json:"extra"`    // extra flags
	Timeout  int    `json:"timeout"`  // seconds, capped
}

type runResp struct {
	OK       bool   `json:"ok"`
	Compiler string `json:"compiler"`
	Std      string `json:"std"`
	Mode     string `json:"mode"`
	Compile  int    `json:"compile_rc"`
	Run      *int   `json:"run_rc"`
	Stdout   string `json:"stdout"`
	Stderr   string `json:"stderr"`
	Output   string `json:"output"` // combined diagnostic stream (compile)
	DurMs    int64  `json:"dur_ms"`
	Err      string `json:"err,omitempty"`
}

func findCompiler(key string) *Compiler {
	for i := range compilers {
		c := &compilers[i]
		if c.Label == key || c.Ver == key || c.Path == key {
			return c
		}
	}
	return nil
}

func ccEnv(c *Compiler) []string {
	env := append([]string{}, os.Environ()...)
	env = setenvList(env, "CC_INC", "") // unused, just keep shape
	// Force English diagnostics (the host's LANG=zh_CN.UTF-8 translates
	// "internal compiler error" to "编译器内部错误", which hides the string a
	// reader/issue would search for).
	env = setenvList(env, "LC_ALL", "C")
	env = setenvList(env, "LANG", "C")
	if c.Kind == "gcc" && c.Ver == "16.2.0" {
		env = setenvList(env, "LD_LIBRARY_PATH", "/mnt/sda1/gccdev/install/lib64")
	}
	if c.Kind == "clang" && strings.HasPrefix(c.Ver, "17") {
		env = setenvList(env, "LD_LIBRARY_PATH", "/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/lib")
	}
	return env
}

func setenvList(env []string, k, v string) []string {
	out := env[:0]
	for _, e := range env {
		if strings.HasPrefix(e, k+"=") {
			continue
		}
		out = append(out, e)
	}
	if v != "" {
		out = append(out, k+"="+v)
	}
	return out
}

// baseArgs builds the common include/lib flags that make every source-built
// compiler link against the one libstdc++ actually on this host.
func baseArgs() []string {
	return []string{
		"-isystem", "/usr/include/c++/11",
		"-isystem", "/usr/include/x86_64-linux-gnu/c++/11",
		"-L/usr/lib/gcc/x86_64-linux-gnu/11",
		// clang 23 (source build) does not add -lstdc++ on its own here, so the
		// link step fails with undefined std::cout. Harmless for every driver.
		"-lstdc++",
	}
}

// sandboxWrap returns the bwrap argv prefix that runs cmd inside a namespace
// with no network, no host /home, read-only system trees and a writable
// /work bind-mounted from workDir (the per-request scratch dir).
func sandboxWrap(workDir string, roWork bool) []string {
	if !sandboxOn {
		return nil
	}
	bindFlag := "--bind"
	if roWork {
		bindFlag = "--ro-bind"
	}
	args := []string{"bwrap", "--unshare-all", "--die-with-parent",
		"--ro-bind", "/usr", "/usr",
		"--ro-bind", "/lib", "/lib",
		"--ro-bind", "/lib64", "/lib64",
		"--ro-bind", "/bin", "/bin",
		"--ro-bind", "/sbin", "/sbin",
		"--ro-bind", "/etc", "/etc",
		"--ro-bind", "/mnt/sda1", "/mnt/sda1",
		"--ro-bind", "/mnt/sda2", "/mnt/sda2",
		"--proc", "/proc", "--dev", "/dev", "--tmpfs", "/tmp",
		bindFlag, workDir, "/work", "--chdir", "/work", "--",
	}
	return args
}

func handleRun(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		http.Error(w, "POST only", http.StatusMethodNotAllowed)
		return
	}
	var req runReq
	body, _ := io.ReadAll(io.LimitReader(r.Body, 4<<20))
	if err := json.Unmarshal(body, &req); err != nil {
		writeJSON(w, 400, map[string]string{"err": "bad json: " + err.Error()})
		return
	}
	c := findCompiler(req.Compiler)
	if c == nil {
		writeJSON(w, 400, map[string]string{"err": "unknown compiler: " + req.Compiler})
		return
	}
	if req.Std == "" {
		req.Std = "c++20"
	}
	// Older clang only accepts the "2b/2a/1z" spellings; normalise when needed.
	req.Std = resolveStd(c, req.Std)
	if req.Mode == "" {
		req.Mode = "compile"
	}
	if req.Timeout <= 0 || req.Timeout > 30 {
		req.Timeout = 15
	}
	if _, err := os.Stat(c.Path); err != nil {
		writeJSON(w, 400, map[string]string{"err": "compiler missing on disk: " + c.Path})
		return
	}

	if sandboxOn {
		_ = os.MkdirAll(sandboxWorkRoot, 0755)
	}
	dir, err := os.MkdirTemp(sandboxWorkRoot, "gdb-local-")
	if err != nil {
		writeJSON(w, 500, map[string]string{"err": err.Error()})
		return
	}
	defer os.RemoveAll(dir)
	src := filepath.Join(dir, "main.cpp")
	if err := os.WriteFile(src, []byte(req.Code), 0644); err != nil {
		writeJSON(w, 500, map[string]string{"err": err.Error()})
		return
	}
	bin := filepath.Join(dir, "a.out")
	// paths as seen INSIDE the sandbox (work dir is bind-mounted at /work)
	srcIn, binIn := src, bin
	if sandboxOn {
		srcIn = "/work/main.cpp"
		binIn = "/work/a.out"
	}

	start := time.Now()
	var args []string
	if c.Kind == "ftlc" {
		// ftlc: C++ is always C++23; -std= accepted; its own headers/runtime.
		args = []string{"-std=" + req.Std}
	} else {
		args = append([]string{"-std=" + req.Std}, baseArgs()...)
	}
	args = append(args, srcIn, "-o", binIn)
	if req.Mode == "compile" {
		if c.Kind == "ftlc" {
			args = append(args, "-fsyntax-only")
		} else {
			args = append(args, "-fsyntax-only")
		}
	}
	if strings.TrimSpace(req.Extra) != "" {
		// Public-facing safety: only a fixed allow-list of harmless flags.
		for _, tok := range strings.Fields(req.Extra) {
			if !allowedExtraFlag(tok) {
				writeJSON(w, 400, map[string]string{"err": "extra flag not allowed: " + tok})
				return
			}
			args = append(args, tok)
		}
	}

	ctx, cancel := contextWithTimeout(req.Timeout)
	defer cancel()
	argv := append(sandboxWrap(dir, false), append([]string{c.Path}, args...)...)
	cmd := exec.CommandContext(ctx, argv[0], argv[1:]...)
	cmd.Env = ccEnv(c)
	var sb, se strings.Builder
	cmd.Stdout = &sb
	cmd.Stderr = &se
	err = cmd.Run()

	resp := runResp{Compiler: c.Label, Std: req.Std, Mode: req.Mode, Stderr: se.String(), Stdout: sb.String()}
	resp.Output = strings.TrimRight(se.String()+sb.String(), "\n")
	if ctx.Err() != nil {
		resp.Err = "timed out after " + fmt.Sprint(req.Timeout) + "s"
		writeJSON(w, 200, resp)
		return
	}
	if err != nil {
		if ee, ok := err.(*exec.ExitError); ok {
			resp.Compile = ee.ExitCode()
		} else {
			resp.Err = err.Error()
			resp.Compile = -1
		}
	} else {
		resp.Compile = 0
	}
	resp.OK = resp.Compile == 0

	if req.Mode == "run" && resp.OK {
		ctx2, cancel2 := contextWithTimeout(req.Timeout)
		defer cancel2()
		rcArgv := append(sandboxWrap(dir, true), binIn)
		rc := exec.CommandContext(ctx2, rcArgv[0], rcArgv[1:]...)
		rc.Env = ccEnv(c)
		if c.Kind == "gcc" && c.Ver == "16.2.0" {
			rc.Env = setenvList(rc.Env, "LD_LIBRARY_PATH", "/mnt/sda1/gccdev/install/lib64")
		}
		var o2, e2 strings.Builder
		rc.Stdout = &o2
		rc.Stderr = &e2
		err2 := rc.Run()
		resp.Stdout = o2.String()
		if e2.Len() > 0 {
			resp.Stderr += e2.String()
		}
		code := 0
		if err2 != nil {
			if ee, ok := err2.(*exec.ExitError); ok {
				code = ee.ExitCode()
			} else {
				code = -1
			}
		}
		resp.Run = &code
	}
	resp.DurMs = time.Since(start).Milliseconds()
	writeJSON(w, 200, resp)
}

// resolveStd maps a canonical -std spelling to one this compiler accepts.
// clang < 17 refuses c++23 and wants c++2b (this is the same trap recorded in
// tools/compilers.tsv). Probed with a trivial TU.
func resolveStd(c *Compiler, std string) string {
	alts := map[string][]string{
		"c++23": {"c++23", "c++2b"},
		"c++20": {"c++20", "c++2a"},
		"c++17": {"c++17", "c++1z"},
		"c++14": {"c++14", "c++1y"},
	}
	try, ok := alts[std]
	if !ok {
		return std
	}
	dir, err := os.MkdirTemp("", "gdb-std-")
	if err != nil {
		return std
	}
	defer os.RemoveAll(dir)
	f := filepath.Join(dir, "e.cpp")
	if err := os.WriteFile(f, []byte("int main(){}\n"), 0644); err != nil {
		return std
	}
	for _, s := range try {
		ctx, cancel := contextWithTimeout(8)
		cmd := exec.CommandContext(ctx, c.Path, "-std="+s, "-fsyntax-only", f)
		cmd.Env = ccEnv(c)
		err := cmd.Run()
		cancel()
		if err == nil {
			return s
		}
	}
	return std
}

var allowedExtraFlags = map[string]bool{
	"-O0": true, "-O1": true, "-O2": true, "-O3": true, "-Os": true,
	"-Wall": true, "-Wextra": true, "-Werror": true, "-pedantic": true,
	"-g": true, "-g0": true, "-g1": true, "-pthread": true,
	"-fno-exceptions": true, "-fno-rtti": true, "-fconcepts-diagnostics-depth=2": true,
}

func allowedExtraFlag(tok string) bool { return allowedExtraFlags[tok] }

func writeJSON(w http.ResponseWriter, code int, v interface{}) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.WriteHeader(code)
	json.NewEncoder(w).Encode(v)
}

// ── official support matrix (parsed from the snapshots) ──────────────────
type MatrixFeature struct {
	Paper   string `json:"paper"`
	Feature string `json:"feature"`
	GCC     string `json:"gcc"`   // cppreference GCC column
	Clang   string `json:"clang"` // cppreference Clang column
	// ClangOfficial is the clang-cxx-status.html verdict for this paper
	// (e.g. "Clang 17", "Clang 19 (Partial)", "No"), when the paper is
	// listed there. Empty when the paper is not on that page.
	ClangOfficial string `json:"clang_official,omitempty"`
}

func handleMatrixAPI(w http.ResponseWriter, r *http.Request) {
	feats := loadMatrix()
	writeJSON(w, 200, map[string]interface{}{"count": len(feats), "features": feats})
}

var assetDir = "assets"

func loadMatrix() []MatrixFeature {
	data, err := os.ReadFile(filepath.Join(assetDir, "cppreference-compiler-support.html"))
	if err != nil {
		return nil
	}
	h := string(data)
	// Each row: <td>...<span id="PxxxxRxx"></span><a ...>PxxxxRxx</a> ... then
	// GCC cell then Clang cell.
	reRow := regexp.MustCompile(`(?s)<tr>.*?</tr>`)
	rePaper := regexp.MustCompile(`id="(P\d+R\d+)"`)
	reIDs := regexp.MustCompile(`<span id="(P\d+R\d+)"`)
	reCell := regexp.MustCompile(`(?s)<td[^>]*>(.*?)</td>`)
	strip := regexp.MustCompile(`<[^>]+>`)
	var out []MatrixFeature
	for _, row := range reRow.FindAllString(h, -1) {
		ids := reIDs.FindStringSubmatch(row)
		if ids == nil {
			continue
		}
		cells := reCell.FindAllStringSubmatch(row, -1)
		if len(cells) < 4 {
			continue
		}
		clean := func(s string) string {
			s = html.UnescapeString(strip.ReplaceAllString(s, " "))
			s = strings.Join(strings.Fields(s), " ")
			s = strings.TrimSpace(s)
			return s
		}
		// cell layout: [feature name][paper][gcc][clang]...
		feat := clean(cells[0][1])
		paper := clean(cells[1][1])
		gcc := clean(cells[2][1])
		clang := clean(cells[3][1])
		if paper == "" {
			paper = strings.Join(rePaper.FindAllStringSubmatch(row, -1)[0], "-")
		}
		out = append(out, MatrixFeature{Paper: paper, Feature: feat, GCC: gcc, Clang: clang})
	}
	// Merge in the clang-cxx-status.html verdicts (keyed by paper id, case-insensitive)
	if cmap := loadClangOfficial(); len(cmap) > 0 {
		for i := range out {
			key := strings.ToUpper(out[i].Paper)
			// The paper cell can carry several ids separated by spaces; try each token.
			for _, tok := range strings.Fields(key) {
				if v, ok := cmap[tok]; ok {
					out[i].ClangOfficial = v
					break
				}
			}
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Paper < out[j].Paper })
	return out
}

// loadClangOfficial parses clang-cxx-status.html into paper-id -> verdict
// (e.g. "Clang 17", "Clang 19 (Partial)", "No").
func loadClangOfficial() map[string]string {
	data, err := os.ReadFile(filepath.Join(assetDir, "clang-cxx-status.html"))
	if err != nil {
		return nil
	}
	h := string(data)
	reRow := regexp.MustCompile(`(?s)<tr[^>]*>.*?</tr>`)
	rePaper := regexp.MustCompile(`(?i)wg21\.link/(p\d+r\d+)`)
	reCell := regexp.MustCompile(`(?s)<td[^>]*>(.*?)</td>`)
	reSummary := regexp.MustCompile(`(?is)<summary>(.*?)</summary>`)
	strip := regexp.MustCompile(`<[^>]+>`)
	clean := func(s string) string {
		s = html.UnescapeString(strip.ReplaceAllString(s, " "))
		return strings.TrimSpace(strings.Join(strings.Fields(s), " "))
	}
	out := map[string]string{}
	for _, row := range reRow.FindAllString(h, -1) {
		m := rePaper.FindStringSubmatch(row)
		if m == nil {
			continue
		}
		paper := strings.ToUpper(m[1])
		cells := reCell.FindAllStringSubmatch(row, -1)
		if len(cells) < 3 {
			continue
		}
		verdict := clean(cells[2][1])
		// <details><summary>Clang 19 (Partial)</summary>...</details>
		if sm := reSummary.FindStringSubmatch(cells[2][1]); sm != nil {
			verdict = clean(sm[1])
		}
		if verdict == "" {
			continue
		}
		out[paper] = verdict
	}
	return out
}

// ── UI ───────────────────────────────────────────────────────────────────
func handleIndex(w http.ResponseWriter, r *http.Request) {
	var opts strings.Builder
	for _, c := range compilers {
		opts.WriteString("<option value=\"" + html.EscapeString(c.Label) + "\">" + html.EscapeString(c.Label) + "</option>")
	}
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprintf(w, indexHTML, opts.String())
}

const indexHTML = `<!doctype html>
<html><head><meta charset="utf-8"><title>godbolt-local (nick-HP)</title>
<style>
body{font-family:system-ui,sans-serif;margin:0;background:#1e1e1e;color:#ddd}
header{padding:10px 16px;background:#252526;border-bottom:1px solid #333}
header h1{margin:0;font-size:16px;color:#4ec9b0}
.wrap{display:flex;flex-wrap:wrap;gap:12px;padding:12px}
.col{flex:1 1 420px;min-width:380px}
textarea{width:100%%;height:260px;font-family:ui-monospace,monospace;font-size:13px;background:#1e1e1e;color:#d4d4d4;border:1px solid #3c3c3c;padding:8px;box-sizing:border-box}
select,input,button{font-size:13px;padding:5px 8px;background:#2d2d2d;color:#ddd;border:1px solid #444;border-radius:3px}
button{cursor:pointer;background:#0e639c;border-color:#0e639c;color:#fff}
button:hover{background:#1177bb}
pre{background:#111;border:1px solid #333;padding:10px;overflow:auto;max-height:420px;white-space:pre-wrap;word-break:break-all;font-family:ui-monospace,monospace;font-size:12px}
.rc{font-weight:bold;margin:6px 0}
.ok{color:#4ec9b0}.bad{color:#f48771}
.tabs{display:flex;gap:4px;margin-bottom:8px}
.tab{padding:6px 12px;cursor:pointer;background:#2d2d2d;border:1px solid #444;border-radius:3px 3px 0 0}
.tab.on{background:#0e639c}
.hide{display:none}
table{border-collapse:collapse;width:100%%;font-size:12px}
td,th{border:1px solid #333;padding:3px 6px;text-align:left}
th{background:#252526}
</style></head>
<body>
<header><h1>godbolt-local · nick-HP 本地编译器探索器</h1></header>
<div class="wrap">
<div class="col">
  <div class="tabs"><div class="tab on" id="tab-compile" onclick="showTab('compile')">编译 / 运行</div>
  <div class="tab" id="tab-matrix" onclick="showTab('matrix')">官方支持矩阵查询</div></div>
  <div id="pane-compile">
    <textarea id="code">#include &lt;iostream&gt;
template&lt;class T&gt; void f(T t){}
template&lt;&gt; void f&lt;decltype([]{return 0;})&gt;(decltype([]{return 0;}) t){}
int main(){ std::cout &lt;&lt; "hi\n"; }
</textarea>
    <div style="margin-top:8px;display:flex;fail-wrap;flex-wrap:wrap;gap:6px;align-items:center">
      <select id="compiler">%s</select>
      <select id="std"><option>c++20</option><option>c++23</option><option>c++17</option><option>c++26</option><option>c++14</option></select>
      <label><input type="checkbox" id="run" checked> 运行</label>
      <button onclick="runCode()">编译 / 运行</button>
    </div>
    <div id="rc" class="rc"></div>
    <pre id="out">（结果将显示在这里）</pre>
  </div>
  <div id="pane-matrix" class="hide">
    <input id="mq" placeholder="搜 P1814R0 / constinit / deducing this" style="width:100%%;box-sizing:border-box" oninput="searchMatrix()">
    <div id="mcount" style="margin:6px 0;font-size:12px;color:#888"></div>
    <table id="mtable"><thead><tr><th>Paper</th><th>Feature</th><th>GCC</th><th>Clang(cppref)</th><th>Clang 官方</th></tr></thead><tbody></tbody></table>
  </div>
</div>
</div>
<script>
function showTab(t){
 document.getElementById('tab-compile').classList.toggle('on',t=='compile');
 document.getElementById('tab-matrix').classList.toggle('on',t=='matrix');
 document.getElementById('pane-compile').classList.toggle('hide',t!='compile');
 document.getElementById('pane-matrix').classList.toggle('hide',t!='matrix');
 if(t=='matrix' && !window._m) loadMatrix();
}
async function runCode(){
 const btn=document.body;
 document.getElementById('rc').textContent='运行中…';
 document.getElementById('out').textContent='';
 const body={code:document.getElementById('code').value,
   compiler:document.getElementById('compiler').value,
   std:document.getElementById('std').value,
   mode:document.getElementById('run').checked?'run':'compile'};
 const r=await fetch('/run',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
 const j=await r.json();
 const rc=document.getElementById('rc');
 if(j.err){rc.innerHTML='<span class="bad">错误: '+esc(j.err)+'</span>';return}
 let s='编译器: '+j.compiler+'  std='+j.std+'  模式='+j.mode+'  ('+j.dur_ms+'ms)<br>';
 s+='编译退出码: <span class="'+(j.compile_rc==0?'ok':'bad')+'">'+j.compile_rc+'</span>';
 if(j.run_rc!==null && j.run_rc!==undefined) s+='　运行退出码: <span class="'+(j.run_rc==0?'ok':'bad')+'">'+j.run_rc+'</span>';
 rc.innerHTML=s;
 let text='';
 if(j.output) text+='--- 编译诊断 ---\n'+j.output+'\n';
 if(j.stdout) text+='--- stdout ---\n'+j.stdout+'\n';
 if(j.stderr && j.stderr.trim()) text+='--- stderr ---\n'+j.stderr+'\n';
 document.getElementById('out').textContent=text||'(无输出)';
}
function esc(s){return (s||'').replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]))}
let _matrix=[];
async function loadMatrix(){
 const r=await fetch('/api/matrix'); const j=await r.json();
 _matrix=j.features||[]; window._m=true; renderMatrix('');
}
function searchMatrix(){ renderMatrix(document.getElementById('mq').value); }
function renderMatrix(q){
 q=q.trim().toLowerCase();
 const rows=(_matrix||[]).filter(x=>!q || x.paper.toLowerCase().includes(q) || (x.feature||'').toLowerCase().includes(q) || (x.gcc||'').toLowerCase().includes(q) || (x.clang||'').toLowerCase().includes(q) || (x.clang_official||'').toLowerCase().includes(q));
 document.getElementById('mcount').textContent='共 '+(_matrix||[]).length+' 条，匹配 '+rows.length+' 条';
 const tb=document.querySelector('#mtable tbody'); tb.innerHTML='';
 for(const x of rows.slice(0,400)){
  const tr=document.createElement('tr');
  for(const v of [x.paper,x.feature,x.gcc,x.clang,x.clang_official||'']){const td=document.createElement('td');td.textContent=v||'';tr.appendChild(td);}
  tb.appendChild(tr);
 }
}
// open the matrix tab directly when the URL asks for it (#matrix or ?tab=matrix)
(function(){ var h=(location.hash||'')+' '+(location.search||'');
  if(h.indexOf('matrix')>=0){ showTab('matrix'); } })();
</script>
</body></html>`

// ── main ─────────────────────────────────────────────────────────────────
func main() {
	addr := flag.String("addr", "0.0.0.0:8123", "listen address")
	assets := flag.String("assets", "", "dir with the official matrix html snapshots")
	sandbox := flag.Bool("sandbox", true, "run compilers/binary inside bubblewrap sandbox")
	workRoot := flag.String("workroot", "/home/nick/godbolt-work", "writable work dir bound into the sandbox at /work")
	flag.Parse()
	sandboxOn = *sandbox
	sandboxWorkRoot = *workRoot
	if *assets != "" {
		assetDir = *assets
	}
	mux := http.NewServeMux()
	mux.HandleFunc("/", handleIndex)
	mux.HandleFunc("/run", handleRun)
	mux.HandleFunc("/api/matrix", handleMatrixAPI)
	mux.HandleFunc("/api/compilers", func(w http.ResponseWriter, r *http.Request) {
		writeJSON(w, 200, map[string]interface{}{"count": len(compilers), "compilers": compilers})
	})
	mux.HandleFunc("/healthz", func(w http.ResponseWriter, r *http.Request) {
		io.WriteString(w, "ok\n")
	})
	fmt.Printf("godbolt-local listening on %s (assets=%s)\n", *addr, assetDir)
	if err := http.ListenAndServe(*addr, mux); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

func contextWithTimeout(sec int) (context.Context, context.CancelFunc) {
	return context.WithTimeout(context.Background(), time.Duration(sec)*time.Second)
}
