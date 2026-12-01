#pragma once
#include <stddef.h>
void HM_InstallForensicCrashHandler(void);
void HM_WriteAuditLine(const char*,...);
void HM_FlightRecord(const char*,const char*,const char*,void*,void*);
void HM_AuditCheckFile(const char*); int HM_CheckPtrValid(const void*,const char*); size_t HM_CheckStackMargin(const char*);
void HM_WriteAuditLine(const char*,...);
void HM_FlightRecord(const char*,const char*,const char*,void*,void*);
void HM_AuditCheckFile(const char*); int HM_CheckPtrValid(const void*,const char*); size_t HM_CheckStackMargin(const char*);
