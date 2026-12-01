#ifndef HM_FORENSIC_H
#define HM_FORENSIC_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void HM_InstallForensicCrashHandler(void);
void HM_FlightRecord(const char *l, const char *e, const char *d, void *p1, void *p2);
void HM_FlightRecord3(const char *l, const char *e, const char *d, void *p1, void *p2, void *p3);
void HM_WriteAuditLine(const char *fmt, ...);
void HM_AuditCheckFile(const char *relPath);
int HM_CheckPtrValid(const void *ptr, const char *label);
size_t HM_CheckStackMargin(const char *where);
#ifdef __cplusplus
}
#endif
#endif
