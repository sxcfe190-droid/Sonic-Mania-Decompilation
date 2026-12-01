#include "hm_forensic.h"
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define RING_CAP 512
#define LINE_CAP 256
static char g_ring[RING_CAP * LINE_CAP];
static volatile int g_ring_seq = 0;
static volatile int g_handler_installed = 0;

void HM_WriteAuditLine(const char *fmt, ...) {
    FILE *f = fopen("SYSTEM_FORENSIC_AUDIT.txt", "a");
    if (!f) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    fprintf(f, "\n");
    va_end(ap);
    fflush(f);
    fclose(f);
}

void HM_FlightRecord(const char *layer, const char *event, const char *detail, void *p1, void *p2) {
    int seq = __sync_fetch_and_add(&g_ring_seq, 1);
    int slot = seq % RING_CAP;
    char *dst = g_ring + (slot * LINE_CAP);
    snprintf(dst, LINE_CAP, "[#%05d][%s] %s | %s | p1=%p p2=%p",
             seq, layer ? layer : "?", event ? event : "?", detail ? detail : "-", p1, p2);
}

static void hm_forensic_sigaction(int sig, siginfo_t *info, void *uctx) {
    (void)uctx;
    int fd = open("CRASH_FORENSIC_REPORT.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        char hdr[1024];
        const char *sname =
            sig == SIGSEGV ? "SIGSEGV (Invalid Memory Read/Write)" :
            sig == SIGBUS  ? "SIGBUS (Bad/Unaligned Pointer)" :
            sig == SIGABRT ? "SIGABRT (Abort / C++ Exception)" :
            sig == SIGILL  ? "SIGILL (Illegal CPU Instruction)" : "OTHER_SIGNAL";
        int n = snprintf(hdr, sizeof(hdr),
            "================================================================\n"
            "SONIC MANIA iOS ULTIMATE FORENSIC CRASH REPORT v3.0\n"
            "================================================================\n"
            "Signal      : %d - %s\n"
            "Fault Addr  : %p\n"
            "Event Count : %d\n\n"
            "--- [1] LAST 128 FLIGHT RECORDER EVENTS (ENGINE + GAME + MOD) ---\n",
            sig, sname, info ? info->si_addr : NULL, g_ring_seq);
        if (n > 0) write(fd, hdr, (size_t)n);

        int total = g_ring_seq;
        int start = total > RING_CAP ? total - RING_CAP : 0;
        for (int i = start; i < total; ++i) {
            const char *line = g_ring + ((i % RING_CAP) * LINE_CAP);
            write(fd, line, strlen(line));
            write(fd, "\n", 1);
        }

        const char *bt_hdr = "\n--- [2] NATIVE ARM64 CALLSTACK BACKTRACE ---\n";
        write(fd, bt_hdr, strlen(bt_hdr));
        void *bt_buf[64];
        int bt_cnt = backtrace(bt_buf, 64);
        backtrace_symbols_fd(bt_buf, bt_cnt, fd);
        fsync(fd);
        close(fd);
    }
    signal(sig, SIG_DFL);
    raise(sig);
}

void HM_InstallForensicCrashHandler(void) {
    if (__sync_lock_test_and_set(&g_handler_installed, 1)) return;
    FILE *f = fopen("SYSTEM_FORENSIC_AUDIT.txt", "w");
    if (f) {
        fprintf(f, "=== SONIC MANIA iOS ULTIMATE SYSTEM FORENSIC AUDIT v3.0 ===\n");
        fflush(f);
        fclose(f);
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = hm_forensic_sigaction;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS,  &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
    sigaction(SIGILL,  &sa, NULL);
    sigaction(SIGTRAP, &sa, NULL);
    HM_FlightRecord("KERNEL", "InstallHandlerV3_ULTIMATE", "POSIX/Mach Signal Trap Active", NULL, NULL);
}
