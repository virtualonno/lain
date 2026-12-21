#ifndef SYSTEM_H
#define SYSTEM_H

#include <sys/types.h>

/* VSync interrupt callback in src/main.c. */
void HandleVSync(void);

/* Custom game heap allocator in src/heap.c. */
void *AllocHeapBlock(int size);
void FreeHeapBlock(void *address);
int InitHeapArea(void *base, int size);
int GetLeftMemory(void);

/* NAPK archive decompressor in src/napk.c. */
void *UnpackNapk(u_char *packed, int packedSize);

/* Host debug log stubs in src/host_log.c. */
void OpenHostLog(const char *path);
void HostLogPrintf(const char *format, ...);
void UnusedHostLogStub1(void);
void UnusedHostLogStub2(void);

#endif
