#include "hm_forensic.h"
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define RING_CAP 128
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

#include <pthread.h>
#include <sys/stat.h>

#if defined(__APPLE__) && defined(__aarch64__)
#include <mach/mach.h>
#include <mach/vm_map.h>
#include <mach-o/dyld.h>
#include <sys/ucontext.h>

#endif

void HM_AuditCheckFile(const char *p) { struct stat st; if (stat(p, &st) == 0) HM_WriteAuditLine("[ASSET_CHECK] OK | %s (%dd bytes)", p, (long long)st.st_size); else HM_WriteAuditLine("[ASSET_CHECK] MISSING | %s (NOT FOUND)", p); }
int HM_CheckPtrValid(const void *ptr, const char *label) { if (!ptr) { HM_WriteAuditLine("[VM_PTR] NULL | %s", label?label:"?"); return 0; } 
#if defined(__APPLE__) && defined(__aarch64__)
vm_address_t a = (vm_address_t)ptr; vm_size_t sz = 0; vm_region_basic_info_data_64_t inf; mach_msg_type_number_t c = VM_REGION_BASIC_INFO_COUNT_64; mach_port_t o = MACH_PORT_NULL; if (vm_region_64(mach_task_self(), &a, &sz, VM_REGION_BASIC_INFO_64, (vm_region_info_t)&inf, &c, &o) != KERN_SUCCESS || (vm_address_t)ptr < a || !(inf.protection & VM_PROT_READ)) { HM_WriteAuditLine("[VM_PTR] INVALID | %s=%p", label?label:"?", ptr); return 0; } 
#endif
 return 1; }
size_t HM_CheckStackMargin(const char *w) { 
#if defined(__APPLE__) && defined(__aarch64__)
pthread_t t = pthread_self(); uintptr_t top = (uintptr_t)pthread_get_stackaddr_np(t); size_t sz = pthread_get_stacksize_np(t); uintptr_t sp = (uintptr_t)&t; size_t m = (sp > (top - sz)) ? (size_t)(sp - (top - sz)) : 0; if (m < 65536) HM_WriteAuditLine("[STACK_WARN] margin=%zu at %s", m, w?w:"?"); return m;
#else
(void)w; return 0; 
#endif
 }
static void hm_write_omega_hw(int fd, void *uctx) { char *b = (char *)malloc(2048); dif: if (!b) return; 
#if defined(__APPLE__) && defined(__aarch64__)

 uintptr_t sl = (uintptr_t)_dyld_get_image_vmaddr_slide(0); int n = snprintf(b, 2048, "\n--- OMEGA HARDWARE & ASLR ---\nASLR_Slide: 0x%lx\n", (unsigned long)sl); if (n > 0) write(fd, b, (size_t)n); if (uctx && ((ucontext_t *)uctx)->uc_mcontext) { struct __darwin_arm_thread_state64 *ts = &((ucontext_t *)uctx)->uc_mcontext->__ss; uint64_t *rx = ts->__x; n = snprintf(b, 2048, "PC:0x%lx UNSLID:0x%x LN:0x%lx SP:0x%lx FP:0x%lx\nx0:0x%x x1:0x%lx x2:0x%lx x3:0x%lx\n", (unsigned long)ts->__pc, (unsigned long)(ts->__pc - sl), (unsigned long)ts->__lr, (unsigned long)ts->__sp, (unsigned long)ts->__fp, (unsigned long)*((rx)+0), (unsigned long)(*(rx+1)), (unsigned long)(*(rx+2)), (unsigned long)(*(rx+7))); if (n > 0) write(fd, b, (size_t)n); } thread_act_array_t tl = NULL; mach_msg_type_number_t tc = 0; thread_t me = mach_thread_self(); if (task_threads(mach_task_self(), &tl, &tc) == KERN_SUCCESS && tl) { for (mach_msg_type_number_t t = 0; t < tc; ++t) { thread_t th = *(tl+t); if (th == me) continue; thread_suspend(th); arm_thread_state64_t s64; mach_msg_type_number_t sc = ARM_THREAD_STATE64_COUNT; if (thread_get_state(th, ARM_THREAD_STATE64, (thread_state_t)&s64, &sc) == KERN_SUCCESS) { n = snprintf(b, 2048, "Thread#%u PC:0x%lx LR:0x%lx\n", t, (unsigned long)s64.__pc, (unsigned long)s64.__lr); if (n > 0) write(fd, b, (size_t)n); } thread_resume(th); } } 
#endif
 (void)uctx; free(b); }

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
            "SONIC MANIA iOS FULL-STACK FORENSIC CRASH REPORT\n"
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
        hm_write_omega_hw(fd,uctx);fsync(fd);
        close(fd);
    }
    signal(sig, SIG_DFL);
    raise(sig);
}

void HM_InstallForensicCrashHandler(void) {
    int f0=open("CRASH_FORENSIC_REPORT.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);if(f0>=0){write(f0,"[ARMED] Forensic Trap Active\n",29);fsync(f0);close(f0);}
    FILE *f = fopen("SYSTEM_FORENSIC_AUDIT.txt", "w");
    if (f) {
        fprintf(f, "=== SYSTEM FORENSIC AUDIT START ===\n");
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
        HM_CheckStackMargin("Boot");
    HM_AuditCheckFile("mods/HYPERMANIA/mod.ini");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Game/GameConfig.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Sprites/Global/HyperSparkle.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Sprites/Global/SuperFlicky.bin");
    HM_AuditCheckFile("mods/HYPERMANIA/Data/Music/Hyper.ogg");
    HM_FlightRecord("KERNEL", "InstallHandler", "POSIX/Mach Signal Trap Active", NULL, NULL);
}
