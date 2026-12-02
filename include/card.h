#ifndef CARD_H
#define CARD_H

typedef struct {
    char text[31];
} CardTitlePrefix;

typedef union {
    char bytes[512];
    struct {
        char flags[4];
        CardTitlePrefix prefix;
    } title;
} CardHeader;

/* Memory card page size in bytes (28 pages of 128 B are read/written per save). */
#define CARD_PAGE_SIZE 128
#define CARD_SAVE_NAME_OFFSET 516

/* CardSaveData.signature: the bytes "NIAL" in memory, "LAIN" read as a word */
#define CARD_SAVE_SIGNATURE 0x4C41494E

/* 4-byte per-node slice saved from Node offset 34 (upper half of flags + unlockedBy). */
#define CARD_NODE_STATE_SIZE 4

typedef struct {
    u_char state[CARD_NODE_STATE_SIZE];
} CardNodeState;

typedef struct {
    u_long signature;
    u_char name[20];
    int loadCount;
    short currentDisc;
    short gatesOpened;
    short p2NodesOpened;
    short upgradesApplied;
    short endRollCount;
    short cursorColumn;
    short cursorRow;
    short otherDiscCursorColumn;
    short otherDiscCursorRow;
    CardNodeState nodes[716];
} CardSaveData;

typedef struct {
    CardHeader header;
    CardSaveData save;
} CardSave;

typedef union {
    u_char bytes[0x2000];
    CardSave contents;
} CardSaveBlock;

#endif
