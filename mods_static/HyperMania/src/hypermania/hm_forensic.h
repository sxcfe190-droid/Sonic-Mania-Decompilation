#ifndef HM_FORENSIC_H
#define HM_FORENSIC_H
#ifdef __cplusplus
extern "C" {
#endif
void HM_InstallForensicCrashHandler(void);
void HM_FlightRecord(const char *layer, const char *event, const char *detail, void *p1, void *p2);
void HM_WriteAuditLine(const char *fmt, ...);
#ifdef __cplusplus
}
#endif
#endif
