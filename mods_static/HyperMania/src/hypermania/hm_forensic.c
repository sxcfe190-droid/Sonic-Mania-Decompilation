#include "hm_forensic.h"
#include <signal.h>
#include <execinfo.h>
#include <dlfcn.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <sys/time.h>
#include <sys/stat.h>
#if defined(__APPLE__)
#include <sys/ucontext.h>
#endif
#define RING_CAP 512
#define LINE_CAP 256
static char *g_ring = NULL;
static volatile int g_ring_seq = 0;
static volatile int g_handler_installed = 0;
static struct timeval g_boot_tv;
static long hm_elapsed_us(void) {
    struct timeval n; gettimeofday(&n, NULL);
    return (n.tv_sec - g_boot_tv.tv_sec) * 1000000L + (n.tv_usec - g_boot_tv.tv_usec);
}
void HM_WriteAuditLine(const char *fmt, ...) {
    FILE *f = fopen("SYSTEM_FORENSIC_AUDIT.txt", "a");
    if (!f) return;
    fprintf(f, "[+%08ldus] ", hm_elapsed_us());
    va_list a; va_start(a, fmt); vfprintf(f, fmt, a); fprintf(f, "\n"); va_end(a);
    fflush(f); fclose(f);
}
void HM_AuditCheckFile(const char *relPath) {
    struct stat st;
    if (stat(relPath, &st) == 0)
        HM_WriteAuditLine("[ASSET_CHECK] OK | %s (%lld bytes)", relPath, (long long)st.st_size);
    else
        HM_WriteAuditLine("[ASSET_CHECK] MISSING | %s (NOT FOUND!)", relPath);
}
void HM_FlightRecord3(const char *l, const char *e, const char *d, void *p1, void *p2, void *p3) {
    if (!g_ring) return;
    int s = __sync_fetch_and_add(&g_ring_seq, 1);
    snprintf(g_ring + ((s % RING_CAP) * LINE_CAP), LINE_CAP,
             "[#%05d][+%08ldus][%s] %s | %s | p1=%p p2=%p p3=%p",
             s, hm_elapsed_us(), l?l:"?", e?e:"?", d?d:"-", p1, p2, p3);
}
void HM_FlightRecord(const char *l, const char *e, const char *d, void *p1, void *p2) {
    HM_FlightRecord3(l, e, d, p1, p2, NULL);
}
static void hm_write_crash_report(const char *reason, int sig, siginfo_t *info, void *uctx) {
    int fd = open("CRASH_FORENSIC_REPORT.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;
    char *buf = (char *)malloc(4096);
    if (!buf) { close(fd); return; }
    int n = snprintf(buf, 4096,
        "=== SONIC MANIA iOS ULTIMATE FORENSIC CRASH REPORT v3.0 ===\n"
        "Trigger:%s Sig:%d Code:%d FaultAddr:%p Elapsed:+%ldus Seq:%d\n\n",
        reason, sig, info?info->si_code:0, info?info->si_addr:NULL, hm_elapsed_us(), g_ring_seq);
    if (n > 0) write(fd, buf, (size_t)n);
#if defined(__APPLE__) && defined(__aarch64__)
    if (uctx && ((ucontext_t *)uctx)->uc_mcontext) {
        __darwin_arm_thread_state64 *ts = &((ucontext_t *)uctx)->uc_mcontext->__ss;
        __darwin_arm_exception_state64 *es = &((ucontext_t *)uctx)->uc_mcontext->__es;
        uint64_t *rx = ts->__x; Dl_info pi; memset(&pi, 0, sizeof(pi)); dladdr((void *)ts->__pc, &pi);
        n = snprintf(buf, 4096,
            "PC:0x%016llx (%s+0x%lx) LR:0x%016llx SP:0x%016llx FP:0x%016llx FAR:0x%016llx ESR:0x%08x\n"
            "x0:%016llx x1:%016llx x2:%016llx x3:%016llx x4:%016llx x5:%016llx x6:%016llx x7:%016llx\n\n",
            ts->__pc, pi.dli_sname?pi.dli_sname:"?",
            pi.dli_saddr?(unsigned long)(ts->__pc-(uintptr_t)pi.dli_saddr):0UL,
            ts->__lr, ts->__sp, ts->__fp, es->__far, es->__esr,
            *(rx+0), *(rx+1), *(rx+2), *(rx+3), *(rx+4), *(rx+5), *(rx+6), *(rx+7));
        if (n > 0) write(fd, buf, (size_t)n);
    }
#endif
    write(fd, "--- SYMBOLIC ARM64 BACKTRACE ---\n", 33);
    void **bt = (void **)malloc(sizeof(void *) * 64);
    if (bt) {
        int cnt = backtrace(bt, 64);
        for (int i = 0; i < cnt; ++i) {
            void *a = *(bt + i); Dl_info d; memset(&d, 0, sizeof(d));
            if (dladdr(a, &d))
                n = snprintf(buf, 4096, "#%-2d 0x%016lx (base+0x%lx) %s + %lu\n", i, (unsigned long)a,
                    d.dli_fbase?(unsigned long)((uintptr_t)a-(uintptr_t)d.dli_fbase):0UL,
                    d.dli_sname?d.dli_sname:"<stripped>",
                    d.dli_saddr?(unsigned long)((uintptr_t)a-(uintptr_t)d.dli_saddr):0UL);
            else
                n = snprintf(buf, 4096, "#%-2d 0x%016lx\n", i, (unsigned long)a);
            if (n > 0) write(fd, buf, (size_t)n);
        }
        free(bt);
    }
    write(fd, "\n--- LAST 512 FLIGHT EVENTS ---\n", 32);
    if (g_ring) {
        int total = g_ring_seq, start = total > RING_CAP ? total - RING_CAP : 0;
        for (int i = start; i < total; ++i) {
            const char *l = g_ring + ((i % RING_CAP) * LINE_CAP);
            write(fd, l, strlen(l)); write(fd, "\n", 1);
        }
    }
    free(buf); fsync(fd); close(fd);
}
static void hm_forensic_sigaction(int sig, siginfo_t *info, void *uctx) {
    hm_write_crash_report("SIGNAL", sig, info, uctx); signal(sig, SIG_DFL); raise(sig);
}
static void hm_forensic_atexit(void) { HM_WriteAuditLine("[PROCESS_EXIT] atexit seq=%d", g_ring_seq); }
void HM_InstallForensicCrashHandler(void) {
    if (__sync_lock_test_and_set(&g_handler_installed, 1)) return;
    g_ring = (char *)calloc(RING_CAP, LINE_CAP);
    gettimeofday(&g_boot_tv, NULL); atexit(hm_forensic_atexit);
    FILE *f = fopen("SYSTEM_FORENSIC_AUDIT.txt", "w");
    if (f) { fprintf(f, "=== SONIC MANIA iOS SYSTEM FORENSIC AUDIT v3.0 ===\n"); fclose(f); }
    struct sigaction sa; memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = hm_forensic_sigaction; sa.sa_flags = SA_SIGINFO | SA_RESETHAND; sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL); sigaction(SIGBUS, &sa, NULL); sigaction(SIGABRT, &sa, NULL);
    sigaction(SIGILL, &sa, NULL); sigaction(SIGTRAP, &sa, NULL);
    HM_FlightRecord("KERNEL", "InstallHandlerV3", "ARM64 Register+Symbol+512Ring Active", NULL, NULL);
    HM_AuditCheckFile("mods/HYPERMANIA/mod.ini");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Game/GameConfig.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Sprites/Global/HyperSparkle.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Sprites/Global/SuperFlicky.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Music/Hyper.ogg");
}
