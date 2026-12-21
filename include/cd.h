#ifndef CD_H
#define CD_H

#include <sys/types.h>

/* One part of a disc file: its first sector, counted from the file's first, and its size in bytes. */
typedef struct {
    int sector;
    int size;
} FilePart;

/* LIBCD defers a pending stream interrupt to LoadDecodedSlice. */
extern u_long StCdIntrFlag;

int InitCdRequests(void);
void HandleCdReady(int status, u_char *result);
int PollCdRequest(int handle);

int RequestFilePartRead(int file, int part, FilePart *parts, void *destAddress);

/* Disc archive part tables (sector offset and byte size per entry). */
extern FilePart gLapksParts[59];
extern FilePart gBinParts[44];
extern FilePart gSndParts[4];
extern FilePart gVoiceParts[639];
extern FilePart gSiteAParts[790];
extern FilePart gSiteBParts[558];

#endif
