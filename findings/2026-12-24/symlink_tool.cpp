// symlink_tool.cpp - inspect / clean symbolic links without relying on kernel
// path resolution (so loops longer than MAXSYMLINKS (40 on Linux) are found and
// named instead of collapsing into a single ELOOP).
//
//   symlink_tool scan   DIR   -> list symlinks that are ok / dangling / cyclic
//   symlink_tool clean  DIR   -> remove every symbolic link under DIR (targets kept)
//
// std::filesystem::recursive_directory_iterator with directory_options::none
// lists a directory symlink without descending into its target, so the walk
// itself can never loop; link chains are resolved one hop at a time with
// symlink_status()/read_symlink(), which never follow the link at all.
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace fs = std::filesystem;

enum class LinkState { ok, dangling, cyclic };

// Resolve one symlink in user space: follow at most `limit` hops.
// Returns the state and (for ok/dangling) the final resolved path.
static std::pair<LinkState, fs::path> resolve(fs::path p, unsigned limit)
{
    std::unordered_set<std::string> seen;
    fs::path cur = p;
    unsigned hops = 0;
    for (;;)
    {
        std::error_code ec;
        fs::file_status st = fs::symlink_status(cur, ec); // lstat: never follows
        if (ec || !fs::exists(st))
            return {LinkState::dangling, cur};
        if (!fs::is_symlink(st))
            return {LinkState::ok, cur};
        std::string key = cur.lexically_normal().string();
        if (!seen.insert(key).second || ++hops > limit)
            return {LinkState::cyclic, cur};
        fs::path target = fs::read_symlink(cur, ec);      // read the link text only
        if (ec)
            return {LinkState::dangling, cur};
        cur = target.is_absolute() ? target : cur.parent_path() / target;
        cur = cur.lexically_normal();
    }
}

int main(int argc, char** argv)
{
    if (argc != 3 || (std::string(argv[1]) != "scan" && std::string(argv[1]) != "clean"))
    {
        std::cerr << "usage: symlink_tool scan|clean DIR\n";
        return 2;
    }
    const bool clean = std::string(argv[1]) == "clean";
    fs::path root = argv[2];
    std::vector<fs::path> links;
    for (const auto& e : fs::recursive_directory_iterator(root, fs::directory_options::none))
        if (e.is_symlink())
            links.push_back(e.path());
    std::sort(links.begin(), links.end());

    // Classify every link first, against the tree as it is now. Removing links
    // during the classification pass would make the rest of a chain look
    // dangling, so the removal pass runs afterwards.
    unsigned ok = 0, dangling = 0, cyclic = 0;
    for (const auto& p : links)
    {
        auto [state, end] = resolve(p, 10000); // our own cap, far above MAXSYMLINKS
        const char* name = state == LinkState::ok ? "ok" :
                           state == LinkState::dangling ? "dangling" : "cyclic";
        std::cout << name << ": " << p.lexically_relative(root).generic_string();
        if (state == LinkState::dangling)
            std::cout << " -> " << end.lexically_relative(root).generic_string();
        std::cout << '\n';
        (state == LinkState::ok ? ok : state == LinkState::dangling ? dangling : cyclic)++;
    }
    if (clean)
        for (const auto& p : links)
            fs::remove(p); // removes the link itself, never its target
    std::cout << "total " << links.size() << ": ok " << ok << ", dangling " << dangling
              << ", cyclic " << cyclic << (clean ? " (removed)" : "") << '\n';
    return cyclic ? 1 : 0;
}
