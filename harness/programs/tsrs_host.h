// Host for the two comparison engines. One invocation runs one verified
// @tsrs/wasm 7.1.0 reactor against a read-only Linux project tree.
#pragma once

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <linux/openat2.h>
#include <string>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>

static void require(bool ok, const char* message)
{
    if (!ok) { std::fprintf(stderr, "%s\n", message); std::exit(125); }
}

static uint8_t* bytes(uint32_t off, size_t count);
static std::string root, staged;
static int project;

static int32_t request(int32_t op, uint32_t ptr, uint32_t len)
{
    const std::string path(reinterpret_cast<char*>(bytes(ptr, len)), len);
    staged.clear();
    if (op < 0 || op > 3 || path.find('\0') != std::string::npos ||
        (path != root && path.compare(0, root.size() + 1, root + "/") != 0)) { return -1; }
    std::string relative;
    for (size_t i = root.size() + 1; i < path.size();) {
        auto end = path.find('/', i);
        auto part = path.substr(i, end - i);
        i = end == std::string::npos ? path.size() : end + 1;
        if (part.empty() || part == ".") { continue; }
        if (part == "..") { return -1; }
        if (!relative.empty()) { relative += '/'; }
        relative += part;
    }
    open_how how = {};
    how.flags = (op == 0 || op == 2 ? O_RDONLY | O_NONBLOCK : O_PATH) | O_CLOEXEC;
    how.resolve = RESOLVE_BENEATH | RESOLVE_NO_SYMLINKS;
    int fd = syscall(SYS_openat2, project, relative.empty() ? "." : relative.c_str(), &how, sizeof(how));
    if (fd < 0) { return -1; }
    struct stat info = {};
    if (fstat(fd, &info)) { close(fd); return -1; }
    if (op == 0) {
        if (!S_ISREG(info.st_mode) || info.st_size < 0 || info.st_size > INT32_MAX) { close(fd); return -1; }
        staged.resize(info.st_size);
        for (size_t at = 0; at < staged.size();) {
            ssize_t got = read(fd, staged.data() + at, staged.size() - at);
            if (got < 0 && errno == EINTR) { continue; }
            if (got <= 0) { staged.clear(); close(fd); return -1; }
            at += got;
        }
    } else if (op == 1) {
        const char* kind = S_ISDIR(info.st_mode) ? "d " : S_ISREG(info.st_mode) ? "f " : "o ";
        staged = kind + std::to_string(info.st_size) + " " +
                 std::to_string(info.st_mtim.tv_sec * 1000000000LL + info.st_mtim.tv_nsec);
    } else if (op == 2) {
        DIR* dir = fdopendir(fd);
        if (!dir) { close(fd); return -1; }
        while (auto* entry = readdir(dir)) {
            if (!std::strcmp(entry->d_name, ".") || !std::strcmp(entry->d_name, "..")) { continue; }
            staged += entry->d_type == DT_DIR ? 'd' : entry->d_type == DT_REG ? 'f' : entry->d_type == DT_LNK ? 'l' : 'o';
            staged += entry->d_name;
            staged += '\0';
        }
        closedir(dir);
    } else {
        staged = relative.empty() ? root : root + "/" + relative;
    }
    if (op != 2) { close(fd); }
    require(staged.size() <= INT32_MAX, "reply too long");
    return int32_t(staged.size());
}

static void take_reply(uint32_t ptr)
{
    std::memcpy(bytes(ptr, staged.size()), staged.data(), staged.size());
    staged.clear();
}

// Match tsrs's npm host. The flags word is zero. TSRS_FAST is read through WASI.
template<class Call>
static int run_tsrs(int argc, char** argv, Call call)
{
    const char* dir = std::getenv("TSRS_BENCH_ROOT");
    require(dir && dir[0] == '/' && dir[1], "missing project root");
    root = dir;
    project = open(dir, O_PATH | O_DIRECTORY | O_CLOEXEC);
    require(project >= 0, "opening project root");
    call("_initialize", 0, 0, 0);
    std::string args = root + '\0' + '0';
    for (int i = 1; i < argc; ++i) { args += '\0'; args += argv[i]; }
    require(args.size() <= INT32_MAX, "request too long");
    auto ptr = call("tsrs_input", 1, 1, int32_t(args.size()));
    std::memcpy(bytes(ptr, args.size()), args.data(), args.size());
    int status = call("tsrs_run", 0, 1, 0);
    close(project);
    return status;
}
