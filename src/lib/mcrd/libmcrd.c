/* Memory card requests, run a step at a time from the VSync callback. */
#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include <stdio.h>
#include <strings.h>
#include <libmcrd.h>
#include "etc_int.h"
#include "mcrd_int.h"

static long _card_exist_back(long *step);
static long _card_accept_back(long *step);
static long _card_read_data_back(long *step);
static long _card_write_data_back(long *step);
static long _card_read_file_back(long *step);
static long _card_write_file_back(long *step);
static long _rslt_to_code(long rslt);
static void _callback_handler(void);
static void _make_file_discrpt(long chan, char *name);

/* 8 bytes of the module's data; nothing reads them. */
static unsigned char libmcrdData[] = { 0x50, 0x73, 0x18, 0x25, 0x9b, 0x53, 0x43, 0x00 };

static long _read_retry = 0;
static long _write_retry = 0;
static long _readfile_retry = 0;
static long _writefile_retry = 0;

static long _exist_retry;
static long _exist_event;
static long _accept_retry;
static long _accept_event;
static long _accept_newcard;
static volatile long _card_known;

/* The request in progress. */
static struct {
    volatile long cmd;
    volatile long result;
    volatile long done;
    long chan;
    long fd;
    long ofs;
    long bytes;
    unsigned long *adrs;
    char file[32];
    MemCB callback;
} _mcr;

/* The command and result of the last request that ended. */
static volatile struct {
    long cmd;
    long result;
    long state;
} _last;

static MemCB _open_callback;

void MemCardInit(long flg)
{
    _card_known = 0;
    _mcr.callback = 0;
    _card_open(flg);
}

void MemCardEnd(void)
{
    _card_close();
}

void MemCardStart(void)
{
    UserFuncInit();
    _mcr.cmd = 0;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.fd = -1;
    _card_start();
    VSyncCallbacks(7, _callback_handler);
}

void MemCardStop(void)
{
    while (_mcr.cmd != 0)
        ;
    VSyncCallbacks(7, 0);
    _card_stop();
}

long MemCardExist(long chan)
{
    if (_mcr.cmd > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    _mcr.cmd = McFuncExist;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.chan = chan;
    UserFuncOpen(_card_exist_back);
    return 1;
}

static long _card_exist_back(long *step)
{
    switch (*step) {
    case 0:
        _exist_event = 0;
        _exist_retry = 0;
        *step = 10;
        /* fall through */
    case 10:
        _clr_card_event();
        _card_info(_mcr.chan);
        (*step)++;
        break;
    case 11:
        if (_chk_card_event() == 0)
            return 0;
        switch (_exist_event = _get_card_event()) {
        case 4:
            _mcr.result = _rslt_to_code(4);
            return 1;
        case 0:
            if ((_card_known & (1 << _mcr.chan)) == 0)
                _exist_event = 4;
            _mcr.result = _rslt_to_code(_exist_event);
            return 1;
        case 1:
        case 2:
            if (++_exist_retry < 5) {
                *step = 10;
                break;
            }
            /* fall through */
        default:
            _card_known &= ~(1 << _mcr.chan);
            _mcr.result = _rslt_to_code(_exist_event);
            return 1;
        }
        break;
    }
    return 0;
}

inline long MemCardAccept(long chan)
{
    if (_mcr.cmd > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    _mcr.cmd = McFuncAccept;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.chan = chan;
    UserFuncOpen(_card_accept_back);
    return 1;
}

static long _card_accept_back(long *step)
{
    switch (*step) {
    case 0:
        _accept_newcard = 0;
        _accept_event = 0;
        _accept_retry = 0;
        UserFuncOpen(_card_exist_back);
        *step = 10;
        break;
    case 10:
        switch (_mcr.result) {
        case McErrNone:
            *step = 30;
            break;
        case McErrNewCard:
            _accept_newcard = 1;
            _card_known |= 1 << _mcr.chan;
            _clr_card_event();
            _card_clear(_mcr.chan);
            *step = 21;
            break;
        default:
            return 1;
        }
        break;
    case 21:
        if (_chk_card_event_x() == 0)
            return 0;
        _get_card_event_x();
        *step = 30;
        /* fall through */
    case 30:
        _clr_card_event();
        _card_load(_mcr.chan);
        (*step)++;
        break;
    case 31:
        if (_chk_card_event() == 0)
            return 0;
        switch (_accept_event = _get_card_event()) {
        case 0:
            _mcr.result = _accept_newcard ? McErrNewCard : McErrNone;
            return 1;
        case 1:
        case 2:
        case 4:
            if (++_accept_retry < 5) {
                *step = 30;
                break;
            }
            /* fall through */
        default:
            if (_accept_event == 4) {
                _mcr.result = McErrNotFormat;
            } else {
                _mcr.result = _rslt_to_code(_accept_event);
            }
            return 1;
        }
        break;
    }
    return 0;
}

long MemCardOpen(long chan, char *file, long flag)
{
    long rslt;
    long retry = 0;

    if (_mcr.fd >= 0) {
        printf("Access Denied. : file already open.\n");
        return -1;
    }
    _make_file_discrpt(chan, _mcr.file);
    strcat(_mcr.file, file);
    _mcr.chan = chan;
    while (1) {
        _clr_card_event();
        if ((_mcr.fd = open(_mcr.file, flag | 0x8000)) >= 0)
            break;
        _open_callback = MemCardCallback(0);
        MemCardAccept(chan);
        MemCardSync(0, 0, &rslt);
        MemCardCallback(_open_callback);
        if (rslt == McErrNewCard)
            continue;
        if (rslt == McErrCardInvalid && ++retry < 5)
            continue;
        if (rslt == McErrNone)
            rslt = McErrFileNotExist;
        return rslt;
    }
    return 0;
}

void MemCardClose(void)
{
    if (_mcr.fd >= 0) {
        close(_mcr.fd);
        _mcr.fd = -1;
    }
}

long MemCardReadData(unsigned long *adrs, long ofs, long bytes)
{
    if (_mcr.fd < 0) {
        printf("Access Denied. : file not open.\n");
        return 0;
    }
    if (_mcr.cmd > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    if (bytes & 0x7f) {
        printf("Access Denied. : invalid data size align\n");
        return 0;
    }
    if (ofs & 0x7f) {
        printf("Access Denied. : invalid offset value align\n");
        return 0;
    }
    _mcr.cmd = McFuncReadData;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.ofs = ofs;
    _mcr.adrs = adrs;
    _mcr.bytes = bytes;
    UserFuncOpen(_card_read_data_back);
    return 1;
}

static long _card_read_data_back(long *step)
{
    long ev;

    switch (*step) {
    case 0:
        _read_retry = 0;
        *step = 10;
        /* fall through */
    case 10:
        while (lseek(_mcr.fd, _mcr.ofs, 0) != _mcr.ofs)
            ;
        _clr_card_event();
        while (read(_mcr.fd, _mcr.adrs, _mcr.bytes) != 0)
            ;
        *step = 30;
        break;
    case 30:
        if (_chk_card_event() == 0)
            return 0;
        ev = _get_card_event();
        if (ev != 0) {
            if (++_read_retry < 4) {
                *step = 10;
                break;
            }
            _mcr.result = _rslt_to_code(ev);
            return 1;
        }
        _mcr.result = _rslt_to_code(0);
        return 1;
    }
    return 0;
}

long MemCardWriteData(unsigned long *adrs, long ofs, long bytes)
{
    if (_mcr.fd < 0) {
        printf("Access Denied. : file not open.\n");
        return 0;
    }
    if (_mcr.cmd > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    if (bytes & 0x7f) {
        printf("Access Denied. : invalid data size align\n");
        return 0;
    }
    if (ofs & 0x7f) {
        printf("Access Denied. : invalid offset value align\n");
        return 0;
    }
    _mcr.cmd = McFuncWriteData;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.ofs = ofs;
    _mcr.adrs = adrs;
    _mcr.bytes = bytes;
    UserFuncOpen(_card_write_data_back);
    return 1;
}

static long _card_write_data_back(long *step)
{
    long ev;

    switch (*step) {
    case 0:
        _write_retry = 0;
        *step = 10;
        break;
    case 30:
        if (_chk_card_event() == 0)
            return 0;
        ev = _get_card_event();
        if (ev != 0) {
            if (++_write_retry < 4) {
                *step = 10;
                break;
            }
            _mcr.result = _rslt_to_code(ev);
            return 1;
        }
        _mcr.result = _rslt_to_code(0);
        return 1;
    case 10:
        while (lseek(_mcr.fd, _mcr.ofs, 0) != _mcr.ofs)
            ;
        _clr_card_event();
        while (write(_mcr.fd, _mcr.adrs, _mcr.bytes) != 0)
            ;
        *step = 30;
        break;
    }
    return 0;
}

long MemCardReadFile(long chan, char *file, unsigned long *adrs, long ofs, long bytes)
{
    if (_mcr.cmd > 0) {
        printf("Access Denied. : system busy\n");
        return 0;
    }
    if (_mcr.fd >= 0) {
        printf("Access Denied. : file already open.\n");
        return 0;
    }
    if (bytes & 0x7f) {
        printf("Access Denied. : invalid data size align\n");
        return 0;
    }
    if (ofs & 0x7f) {
        printf("Access Denied. : invalid offset value align\n");
        return 0;
    }
    _make_file_discrpt(chan, _mcr.file);
    strcat(_mcr.file, file);
    _mcr.cmd = McFuncReadFile;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.ofs = ofs;
    _mcr.adrs = adrs;
    _mcr.bytes = bytes;
    _mcr.chan = chan;
    UserFuncOpen(_card_read_file_back);
    return 1;
}

static long _card_read_file_back(long *step)
{
    switch (*step) {
    case 0:
        _readfile_retry = 0;
        UserFuncOpen(_card_exist_back);
        *step = 10;
        break;
    case 10:
        if (_mcr.result != McErrNone)
            return 1;
        if ((_mcr.fd = open(_mcr.file, 0x8001)) < 0) {
            _mcr.result = McErrFileNotExist;
            return 1;
        }
        /* fall through */
    case 11:
        *step = 20;
        UserFuncOpen(_card_read_data_back);
        return 0;
    case 20:
        close(_mcr.fd);
        _mcr.fd = -1;
        return 1;
    }
    return 0;
}

long MemCardWriteFile(long chan, char *file, unsigned long *adrs, long ofs, long bytes)
{
    if (_mcr.cmd > 0) {
        printf("Access Denied. : system busy\n");
        return 0;
    }
    if (_mcr.fd >= 0) {
        printf("Access Denied. : file already open.\n");
        return 0;
    }
    if (bytes & 0x7f) {
        printf("Access Denied. : invalid data size align\n");
        return 0;
    }
    if (ofs & 0x7f) {
        printf("Access Denied. : invalid offset value align\n");
        return 0;
    }
    _make_file_discrpt(chan, _mcr.file);
    strcat(_mcr.file, file);
    _mcr.cmd = McFuncWriteFile;
    _mcr.result = 0;
    _mcr.done = 0;
    _mcr.ofs = ofs;
    _mcr.adrs = adrs;
    _mcr.bytes = bytes;
    _mcr.chan = chan;
    UserFuncOpen(_card_write_file_back);
    return 1;
}

static long _card_write_file_back(long *step)
{
    switch (*step) {
    case 0:
        _writefile_retry = 0;
        UserFuncOpen(_card_exist_back);
        *step = 10;
        break;
    case 10:
        if (_mcr.result != McErrNone)
            return 1;
        if ((_mcr.fd = open(_mcr.file, 0x8001)) < 0) {
            _mcr.result = McErrFileNotExist;
            return 1;
        }
        /* fall through */
    case 11:
        *step = 20;
        UserFuncOpen(_card_write_data_back);
        return 0;
    case 20:
        close(_mcr.fd);
        _mcr.fd = -1;
        return 1;
    }
    return 0;
}

long MemCardGetDirentry(long chan, char *name, struct DIRENTRY *dir, long *files, long ofs, long max)
{
    char path[32];
    struct DIRENTRY entry;
    long rslt;
    long retry;
    long i;
    long count;
    struct DIRENTRY *found;

    if (_mcr.cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }
    _make_file_discrpt(chan, path);
    strcat(path, name);
    retry = 0;
    rslt = 0;
    _card_known |= 1 << _mcr.chan;
    count = 0;
    for (i = 0; i < ofs + max; i++) {
        if (i == 0) {
            while (1) {
                _clr_card_event();
                if ((found = firstfile(path, &entry)) != 0)
                    break;
                if ((rslt = _rslt_to_code(_get_card_event_x())) == McErrNone)
                    break;
                if (++retry >= 4) {
                    _open_callback = MemCardCallback(0);
                    MemCardAccept(chan);
                    MemCardSync(0, 0, &rslt);
                    MemCardCallback(_open_callback);
                    return rslt;
                }
            }
        } else {
            found = nextfile(&entry);
        }
        if (found == 0)
            break;
        if (i >= ofs && dir != 0) {
            dir[count++] = entry;
        }
    }
    if (files != 0)
        *files = count;
    return McErrNone;
}

MemCB MemCardCallback(MemCB func)
{
    MemCB old = _mcr.callback;

    _mcr.callback = func;
    return old;
}

inline long MemCardSync(long mode, long *cmds, long *rslt)
{
    long cmd, result;

    if (_mcr.cmd == 0 && _mcr.done == 0)
        return -1;
    cmd = _mcr.cmd;
    result = _mcr.result;
    if (mode == 0) {
        while (_mcr.done == 0)
            ;
        if (rslt)
            *rslt = _last.result;
        if (cmds)
            *cmds = _last.cmd;
        _mcr.done = 0;
        return 1;
    }
    if (_mcr.done == 0) {
        if (rslt)
            *rslt = result;
        if (cmds)
            *cmds = cmd;
        return 0;
    }
    if (rslt)
        *rslt = _last.result;
    if (cmds)
        *cmds = _last.cmd;
    _mcr.done = 0;
    return 1;
}

long MemCardCreateFile(long chan, char *file, long blocks)
{
    char path[32];
    long rslt;
    long fd;
    long retry = 0;

    if (_mcr.cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }
    _make_file_discrpt(chan, path);
    strcat(path, file);
    _card_known |= 1 << _mcr.chan;
    if ((fd = open(path, 1)) >= 0) {
        close(fd);
        return McErrAlreadyExist;
    }
    while (1) {
        if ((fd = open(path, (blocks << 16) | 0x200)) >= 0)
            break;
        _open_callback = MemCardCallback(0);
        MemCardAccept(chan);
        MemCardSync(0, 0, &rslt);
        MemCardCallback(_open_callback);
        /* Original: MemCardAccept sets _mcr.cmd before MemCardSync writes rslt; initializing rslt changes LIBMCRD bytes */
        if (rslt == McErrNone)
            return McErrBlockFull;
        if (rslt == McErrNewCard)
            continue;
        if (rslt == McErrCardInvalid && ++retry < 4)
            continue;
        if (rslt == McErrNone)
            rslt = McErrFileNotExist;
        return rslt;
    }
    close(fd);
    return McErrNone;
}

long MemCardDeleteFile(long chan, char *file)
{
    char path[32];
    long rslt;
    long retry = 0;

    if (_mcr.cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }
    _make_file_discrpt(chan, path);
    strcat(path, file);
    _card_known |= 1 << _mcr.chan;
    while (1) {
        if ((rslt = erase(path)) != 0)
            break;
        _open_callback = MemCardCallback(0);
        MemCardAccept(chan);
        MemCardSync(0, 0, &rslt);
        MemCardCallback(_open_callback);
        if (rslt == McErrNewCard)
            continue;
        if (rslt == McErrCardInvalid && ++retry < 4)
            continue;
        if (rslt == McErrNone)
            rslt = McErrFileNotExist;
        return rslt;
    }
    return McErrNone;
}

long MemCardFormat(long chan)
{
    char path[64];

    if (_mcr.cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }
    _card_known |= 1 << _mcr.chan;
    _make_file_discrpt(chan, path);
    _clr_card_event();
    format(path);
    return _rslt_to_code(_get_card_event_x());
}

long MemCardUnformat(long chan)
{
    char buf[128];
    long i;

    if (_mcr.cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }
    for (i = 0; i < 128; i++) {
        buf[i] = -1;
    }
    for (i = 0; i < 15; i++) {
        _clr_card_event();
        _new_card();
        _card_write(chan, i, (unsigned char *)buf);
        if (_get_card_event_x() != 0)
            return 0;
    }
    return 1;
}

static long _rslt_to_code(long rslt)
{
    long code = McErrNone;

    switch (rslt) {
    case 0:
        break;
    case 2:
        code = McErrCardNotExist;
        break;
    case 4:
        code = McErrNewCard;
        break;
    case 1:
        code = McErrCardInvalid;
        break;
    default:
        code = rslt | McErrExtend;
        break;
    }
    return code;
}

static void _callback_handler(void)
{
    MemCB func;

    if (UserFuncComplete())
        return;
    UserFuncExecute();
    if (UserFuncComplete() == 0)
        return;
    _mcr.done = 1;
    _last.cmd = _mcr.cmd;
    _last.result = _mcr.result;
    func = _mcr.callback;
    _mcr.cmd = 0;
    _mcr.result = 0;
    if (func)
        func(_last.cmd, _last.result);
}

static void _make_file_discrpt(long chan, char *name)
{
    strcpy(name, "bu00:");
    name[2] = '0' + chan / 16;
    name[3] = '0' + chan % 16;
}
