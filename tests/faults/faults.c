/* Bad days for a program, on purpose. Loaded before the C library (LD_PRELOAD, or DYLD_INSERT_LIBRARIES on macOS), it counts the calls
 * that change a disk and lets one of them fail. No part of glade: the rows build it and give it to a worker.
 *
 *     GLADE_FAULT="CALL N WHAT [M]"
 *
 * CALL is a name below, or `any` for all of them. N is which one, from 1. WHAT is a number of <errno.h> to fail with, and then M is how many in a row fail, if it is more than one, `kill` to end the
 * process before the call is made, `killed` to end it when the call is done, `short` to let a write or a copy do only M bytes, or
 * `slow` to let this one and all after it wait M milliseconds first.
 * GLADE_COUNT names a file into which the names of all calls are written, one a line, in the order in which they were made. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#ifdef __APPLE__
#include <copyfile.h>
#include <sys/clonefile.h>
#define REAL(name) name
#define NEW(name) bad_##name
#define TAKE(name) __attribute__((used)) static struct { const void *a, *b; } take_##name __attribute__((section("__DATA,__interpose"))) = {(const void *)bad_##name, (const void *)name};
#else
#include <dlfcn.h>
#define REAL(name) ((__typeof__(&name))dlsym(RTLD_NEXT, #name))
#define NEW(name) name
#define TAKE(name)
#endif

static int made, ends_after;
static long shorter;

static void die(void) { kill(getpid(), SIGKILL); for (;;) pause(); }

/* Whether this call is to fail, with errno set. The pipes to the window are not a disk and never come here. */
static int fails(const char *name) {
    const char *list = getenv("GLADE_COUNT"), *say = getenv("GLADE_FAULT");
    char call[32], what[32];
    int n = 0;
    long m = 0;
    ends_after = 0;
    shorter = -1;
    if (list) {
        int f = REAL(open)(list, O_WRONLY | O_APPEND);
        if (f >= 0) { dprintf(f, "%s\n", name); close(f); }
    }
    if (!say || sscanf(say, "%31s %d %31s %ld", call, &n, what, &m) < 3) return 0;
    if (strcmp(call, "any") && strcmp(call, name)) return 0;
    ++made;
    if (!strcmp(what, "slow")) { if (made >= n) usleep(m * 1000); return 0; }
    if (atoi(what) && made > n && made < n + m) { errno = atoi(what); return 1; }
    if (made != n) return 0;
    if (!strcmp(what, "kill")) die();
    if (!strcmp(what, "killed")) { ends_after = 1; return 0; }
    if (!strcmp(what, "short")) { shorter = m; return 0; }
    errno = atoi(what);
    return 1;
}

static int is_file(int f) { struct stat s; return !fstat(f, &s) && S_ISREG(s.st_mode); }

#define DONE(type, call) do { type got = call; int e = errno; if (ends_after) die(); errno = e; return got; } while (0)

int NEW(mkdirat)(int d, const char *p, mode_t m) { if (fails("mkdirat")) return -1; DONE(int, REAL(mkdirat)(d, p, m)); }
TAKE(mkdirat)
int NEW(unlinkat)(int d, const char *p, int f) { if (fails("unlinkat")) return -1; DONE(int, REAL(unlinkat)(d, p, f)); }
TAKE(unlinkat)
int NEW(linkat)(int a, const char *p, int b, const char *q, int f) { if (fails("linkat")) return -1; DONE(int, REAL(linkat)(a, p, b, q, f)); }
TAKE(linkat)
int NEW(symlinkat)(const char *t, int d, const char *p) { if (fails("symlinkat")) return -1; DONE(int, REAL(symlinkat)(t, d, p)); }
TAKE(symlinkat)
int NEW(rename)(const char *a, const char *b) { if (fails("rename")) return -1; DONE(int, REAL(rename)(a, b)); }
TAKE(rename)
int NEW(renameat)(int a, const char *p, int b, const char *q) { if (fails("rename")) return -1; DONE(int, REAL(renameat)(a, p, b, q)); }
TAKE(renameat)
int NEW(flock)(int f, int how) { if (fails("flock")) return -1; DONE(int, REAL(flock)(f, how)); }
TAKE(flock)
int NEW(fsync)(int f) { if (fails("fsync")) return -1; DONE(int, REAL(fsync)(f)); }
TAKE(fsync)
int NEW(fchmod)(int f, mode_t m) { if (fails("fchmod")) return -1; DONE(int, REAL(fchmod)(f, m)); }
TAKE(fchmod)
int NEW(utimensat)(int d, const char *p, const struct timespec t[2], int f) { if (fails("utimensat")) return -1; DONE(int, REAL(utimensat)(d, p, t, f)); }
TAKE(utimensat)
ssize_t NEW(write)(int f, const void *b, size_t n) {
    if (!is_file(f)) return REAL(write)(f, b, n);
    if (fails("write")) return -1;
    if (shorter >= 0 && (size_t)shorter < n) n = shorter;
    DONE(ssize_t, REAL(write)(f, b, n));
}
TAKE(write)
int NEW(openat)(int d, const char *p, int how, ...) {
    mode_t m = 0;
    if (how & O_CREAT) { va_list v; va_start(v, how); m = va_arg(v, int); va_end(v); if (fails("create")) return -1; }
    DONE(int, REAL(openat)(d, p, how, m));
}
TAKE(openat)
#ifdef __APPLE__
int bad_fcntl(int f, int what, ...) {
    va_list v; va_start(v, what); void *a = va_arg(v, void *); va_end(v);
    if (what == F_FULLFSYNC && fails("fsync")) return -1;
    if (what != F_FULLFSYNC) return fcntl(f, what, a);
    DONE(int, fcntl(f, what, a));
}
TAKE(fcntl)
int bad_fcopyfile(int a, int b, copyfile_state_t s, copyfile_flags_t f) { if (fails("copy")) return -1; DONE(int, fcopyfile(a, b, s, f)); }
TAKE(fcopyfile)
#else
ssize_t copy_file_range(int a, off64_t *x, int b, off64_t *y, size_t n, unsigned f) {
    if (fails("copy")) return -1;
    if (shorter >= 0 && (size_t)shorter < n) n = shorter;
    DONE(ssize_t, REAL(copy_file_range)(a, x, b, y, n, f));
}
#include <sys/sendfile.h>
ssize_t sendfile(int o, int i, off_t *x, size_t n) {
    if (fails("copy")) return -1;
    if (shorter >= 0 && (size_t)shorter < n) n = shorter;
    DONE(ssize_t, REAL(sendfile)(o, i, x, n));
}
#endif
