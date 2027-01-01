// Self-contained Linux launcher for Bloodnotes.
//
// The release binary is this small ELF with the real Bloodnotes executable and
// `libpdfium.so` appended behind it, followed by a fixed 48-byte footer. On launch the
// launcher extracts both payload files into a content-addressed per-user cache directory,
// points the loader at that directory, and execs the real binary. This keeps the Linux
// download a single working file (including the in-app updater, which replaces the launcher),
// while PDFium remains an ordinary prebuilt shared library at runtime.
//
// Layout: [launcher ELF][real binary][libpdfium.so][BnPackFooter]

#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700
#define _FILE_OFFSET_BITS 64

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

#define BN_PACK_MAGIC "BNWRAP01"

typedef struct {
    unsigned char magic[8];
    uint64_t bin_off;
    uint64_t bin_len;
    uint64_t lib_off;
    uint64_t lib_len;
    uint64_t cache_id;
} BnPackFooter;

_Static_assert(sizeof(BnPackFooter) == 48, "unexpected BnPackFooter layout");

static void report_errno(const char *what, const char *path) {
    fprintf(stderr, "bloodnotes: %s %s: %s\n", what, path, strerror(errno));
}

static int mkdir_p(const char *path) {
    char tmp[PATH_MAX];
    size_t len = strlen(path);
    if (len == 0u || len >= sizeof(tmp)) {
        errno = ENAMETOOLONG;
        return -1;
    }
    memcpy(tmp, path, len + 1u);
    if (tmp[len - 1u] == '/') tmp[len - 1u] = '\0';
    for (char *p = tmp + (tmp[0u] == '/' ? 1u : 0u); *p != '\0'; p++) {
        if (*p == '/') {
            *p = '\0';
            if (mkdir(tmp, 0700) != 0 && errno != EEXIST) return -1;
            *p = '/';
        }
    }
    if (mkdir(tmp, 0700) != 0 && errno != EEXIST) return -1;
    return 0;
}

static int try_runtime_dir(const char *candidate, char *out, size_t cap) {
    if (candidate == NULL || candidate[0] == '\0') return -1;
    if ((size_t)snprintf(out, cap, "%s", candidate) >= cap) {
        errno = ENAMETOOLONG;
        return -1;
    }
    return mkdir_p(out);
}

static int ensure_runtime_dir(char *out, size_t cap, uint64_t cache_id) {
    const char *xdg = getenv("XDG_CACHE_HOME");
    if (xdg != NULL && xdg[0] != '\0') {
        char path[PATH_MAX];
        if ((size_t)snprintf(path, sizeof(path), "%s/bloodnotes/runtime/%016llx",
                             xdg, (unsigned long long)cache_id) < sizeof(path)
            && try_runtime_dir(path, out, cap) == 0) {
            return 0;
        }
    }
    const char *home = getenv("HOME");
    if (home != NULL && home[0] != '\0') {
        char path[PATH_MAX];
        if ((size_t)snprintf(path, sizeof(path), "%s/.cache/bloodnotes/runtime/%016llx",
                             home, (unsigned long long)cache_id) < sizeof(path)
            && try_runtime_dir(path, out, cap) == 0) {
            return 0;
        }
    }
    char fallback[PATH_MAX];
    if ((size_t)snprintf(fallback, sizeof(fallback), "/tmp/bloodnotes-runtime-%lu/%016llx",
                         (unsigned long)getuid(), (unsigned long long)cache_id) < sizeof(fallback)
        && try_runtime_dir(fallback, out, cap) == 0) {
        return 0;
    }
    return -1;
}

static int file_matches(const char *path, uint64_t expected, int need_exec) {
    struct stat st;
    if (stat(path, &st) != 0) return 0;
    if (!S_ISREG(st.st_mode) || (uint64_t)st.st_size != expected) return 0;
    if (need_exec ? (access(path, X_OK) != 0) : (access(path, R_OK) != 0)) return 0;
    return 1;
}

static int extract_range(int src_fd, uint64_t off, uint64_t len, const char *dst, mode_t mode) {
    char tmp[PATH_MAX];
    if ((size_t)snprintf(tmp, sizeof(tmp), "%s.tmp.%ld", dst, (long)getpid()) >= sizeof(tmp)) {
        errno = ENAMETOOLONG;
        return -1;
    }
    int out = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, mode);
    if (out < 0) return -1;
    char buf[1u << 20];
    uint64_t done = 0u;
    while (done < len) {
        size_t want = (len - done) > (uint64_t)sizeof(buf) ? sizeof(buf) : (size_t)(len - done);
        ssize_t n = pread(src_fd, buf, want, (off_t)(off + done));
        if (n < 0) {
            if (errno == EINTR) continue;
            close(out);
            unlink(tmp);
            return -1;
        }
        if (n == 0) {
            errno = EIO;
            close(out);
            unlink(tmp);
            return -1;
        }
        size_t wrote = 0u;
        while (wrote < (size_t)n) {
            ssize_t w = write(out, buf + wrote, (size_t)n - wrote);
            if (w < 0) {
                if (errno == EINTR) continue;
                close(out);
                unlink(tmp);
                return -1;
            }
            wrote += (size_t)w;
        }
        done += (uint64_t)n;
    }
    if (fchmod(out, mode) != 0) {
        close(out);
        unlink(tmp);
        return -1;
    }
    if (close(out) != 0) {
        unlink(tmp);
        return -1;
    }
    if (rename(tmp, dst) != 0) {
        unlink(tmp);
        return -1;
    }
    return 0;
}

static int self_path(char *out, size_t cap, const char *argv0) {
    ssize_t n = readlink("/proc/self/exe", out, cap - 1u);
    if (n > 0 && (size_t)n < cap) {
        out[n] = '\0';
        return 0;
    }
    if (argv0 != NULL && argv0[0] != '\0' && realpath(argv0, out) != NULL) return 0;
    return -1;
}

int main(int argc, char **argv) {
    char self[PATH_MAX];
    if (self_path(self, sizeof(self), argc > 0 ? argv[0] : NULL) != 0) {
        fprintf(stderr, "bloodnotes: could not locate launcher executable\n");
        return 127;
    }
    int fd = open(self, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        report_errno("cannot open", self);
        return 127;
    }
    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)
        || (uint64_t)st.st_size < (uint64_t)sizeof(BnPackFooter)) {
        fprintf(stderr, "bloodnotes: launcher payload is missing (not a packed binary?)\n");
        close(fd);
        return 127;
    }
    const uint64_t footer_off = (uint64_t)st.st_size - (uint64_t)sizeof(BnPackFooter);
    BnPackFooter f;
    if (pread(fd, &f, sizeof(f), (off_t)footer_off) != (ssize_t)sizeof(f)
        || memcmp(f.magic, BN_PACK_MAGIC, sizeof(f.magic)) != 0) {
        fprintf(stderr, "bloodnotes: launcher payload footer is invalid\n");
        close(fd);
        return 127;
    }
    if (f.bin_off > footer_off || f.bin_len == 0u || f.bin_len > footer_off - f.bin_off
        || f.bin_off + f.bin_len != f.lib_off
        || f.lib_off > footer_off || f.lib_len == 0u || f.lib_len > footer_off - f.lib_off
        || f.lib_off + f.lib_len != footer_off) {
        fprintf(stderr, "bloodnotes: launcher payload bounds are invalid\n");
        close(fd);
        return 127;
    }

    char dir[PATH_MAX];
    if (ensure_runtime_dir(dir, sizeof(dir), f.cache_id) != 0) {
        fprintf(stderr, "bloodnotes: cannot create runtime cache directory: %s\n", strerror(errno));
        close(fd);
        return 127;
    }
    char bin_path[PATH_MAX];
    char lib_path[PATH_MAX];
    if ((size_t)snprintf(bin_path, sizeof(bin_path), "%s/bloodnotes", dir) >= sizeof(bin_path)
        || (size_t)snprintf(lib_path, sizeof(lib_path), "%s/libpdfium.so", dir) >= sizeof(lib_path)) {
        fprintf(stderr, "bloodnotes: runtime path is too long\n");
        close(fd);
        return 127;
    }
    if (!file_matches(bin_path, f.bin_len, 1)) {
        if (extract_range(fd, f.bin_off, f.bin_len, bin_path, 0755) != 0) {
            report_errno("cannot extract", bin_path);
            close(fd);
            return 127;
        }
    }
    if (!file_matches(lib_path, f.lib_len, 0)) {
        if (extract_range(fd, f.lib_off, f.lib_len, lib_path, 0644) != 0) {
            report_errno("cannot extract", lib_path);
            close(fd);
            return 127;
        }
    }
    close(fd);

    if (setenv("BLOODNOTES_LAUNCHER", self, 1) != 0) {
        fprintf(stderr, "bloodnotes: cannot set launcher environment: %s\n", strerror(errno));
        return 127;
    }
    // Keep any user LD_LIBRARY_PATH in a separate variable so repeated launcher/updater
    // generations do not keep prepending old runtime directories to LD_LIBRARY_PATH.
    const char *base_ld = getenv("BLOODNOTES_ORIG_LD_LIBRARY_PATH");
    if (base_ld == NULL) {
        const char *inherited = getenv("LD_LIBRARY_PATH");
        if (inherited == NULL) inherited = "";
        (void)setenv("BLOODNOTES_ORIG_LD_LIBRARY_PATH", inherited, 1);
        base_ld = getenv("BLOODNOTES_ORIG_LD_LIBRARY_PATH");
    }
    if (base_ld == NULL) base_ld = "";
    if (base_ld[0] != '\0') {
        size_t need = strlen(dir) + 1u + strlen(base_ld) + 1u;
        char *ld = (char *)malloc(need);
        if (ld != NULL) {
            (void)snprintf(ld, need, "%s:%s", dir, base_ld);
            (void)setenv("LD_LIBRARY_PATH", ld, 1);
            free(ld);
        }
    } else {
        (void)setenv("LD_LIBRARY_PATH", dir, 1);
    }

    char **nargv = (char **)calloc((size_t)argc + 1u, sizeof(char *));
    if (nargv == NULL) {
        fprintf(stderr, "bloodnotes: out of memory\n");
        return 127;
    }
    for (int i = 0; i < argc; i++) nargv[i] = argv[i];
    nargv[argc] = NULL;
    execv(bin_path, nargv);
    report_errno("cannot execute", bin_path);
    return 127;
}
