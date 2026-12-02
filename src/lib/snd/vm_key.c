/* Voice-manager key-on and key-off of sequence and sound-effect notes. */

#include <sys/types.h>
#include <libsnd.h>

#include "snd_int.h"
#include "snd_vm_int.h"
#include "vm/vm_aloc2.h"
#include "vm_f.h"
#include "vm/vm_n2p.h"
#include "vm/vm_no1.h"
#include "vm/vm_nowof.h"
#include "vm/vm_nowon.h"
#include "vm/vm_vsu.h"

extern long _snd_vmask;

int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note,
               unsigned short vol, unsigned short pan)
{
    unsigned char vags[128];
    unsigned char tones[128];
    SndSeqScore *score;
    unsigned short tone_index;
    unsigned char count;
    unsigned char i;
    int result;

    result = 0;
    score = _ss_score[seq_sep_no & 0xff] + ((seq_sep_no & 0xff00) >> 8);
    if (_SsVmVSetUp(vabId, prog) != 0) {
        return -1;
    }
    _svm_cur.seq_sep_no = seq_sep_no;
    _svm_cur.note = note;
    _svm_cur.fine = 0;
    if (seq_sep_no == SVM_SEQ_UTILITY) {
        _svm_cur.vol = vol;
    } else {
        _svm_cur.vol = vol * score->vol[score->channel] / 127;
    }
    _svm_cur.pan = pan;
    _svm_cur.prog_mvol = _svm_pg[prog].mvol;
    _svm_cur.prog_mpan = _svm_pg[prog].mpan;
    _svm_cur.tones = _svm_pg[prog].tones;
    if (_svm_cur.prog_index >= _svm_vh->ps) {
        return -1;
    }
    if (vol == 0) {
        result = _SsVmKeyOff(seq_sep_no, vabId, prog, note);
    } else {
        count = _SsVmSelectToneAndVag(tones, vags);
        for (i = 0; i < count; i++) {
            _svm_cur.vag_idx = vags[i];
            _svm_cur.tone = tones[i];
            tone_index = _svm_cur.tone + _svm_cur.prog_index * VAB_TONES_PER_PROG;
            _svm_cur.tone_prior = _svm_tn[tone_index].prior;
            _svm_cur.tone_vol = _svm_tn[tone_index].vol;
            _svm_cur.tone_pan = _svm_tn[tone_index].pan;
            _svm_cur.tone_center = _svm_tn[tone_index].center;
            _svm_cur.tone_shift = _svm_tn[tone_index].shift;
            _svm_cur.tone_mode = _svm_tn[tone_index].mode;
            _svm_cur.voice = _SsVmAlloc(0);
            if (_svm_cur.voice < _SsVmMaxVoice) {
                _svm_voice[_svm_cur.voice].keystat = KEYSTAT_TONE;
                _svm_voice[_svm_cur.voice].age = 0;
                _svm_voice[_svm_cur.voice].seq_sep_no = seq_sep_no;
                _svm_voice[_svm_cur.voice].vab_id = (signed char)_svm_cur.vab_id;
                _svm_voice[_svm_cur.voice].prog_index = _svm_cur.prog_index;
                _svm_voice[_svm_cur.voice].prog = prog;
                if (seq_sep_no != SVM_SEQ_UTILITY) {
                    _svm_voice[_svm_cur.voice].vol = vol;
                    _svm_voice[_svm_cur.voice].channel = score->channel;
                }
                _svm_voice[_svm_cur.voice].pan = pan;
                _svm_voice[_svm_cur.voice].tone = _svm_cur.tone;
                _svm_voice[_svm_cur.voice].note = note;
                _svm_voice[_svm_cur.voice].prior = _svm_cur.tone_prior;
                _svm_voice[_svm_cur.voice].vag_id = _svm_cur.vag_idx;
                _SsVmDoAllocate();
                if (_svm_cur.vag_idx == SVM_VAG_NOISE) {
                    vmNoiseOn(_svm_cur.voice);
                } else {
                    _SsVmKeyOnNow(count, note2pitch());
                }
                result |= 1 << _svm_cur.voice;
            } else {
                result = -1;
            }
        }
    }
    return result;
}

int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note)
{
    unsigned char i;
    int count;

    count = 0;
    for (i = 0; i < _SsVmMaxVoice; i++) {
        if (_snd_vmask & (1 << i)) {
            continue;
        }
        if (_svm_voice[i].note == note && _svm_voice[i].prog == prog
            && _svm_voice[i].seq_sep_no == seq_sep_no && _svm_voice[i].vab_id == vabId) {
            if (_svm_voice[i].vag_id == SVM_VAG_NOISE) {
                vmNoiseOff(i);
            } else {
                _svm_cur.voice = i;
                _SsVmKeyOffNow(0);
            }
            count++;
        }
    }
    return count;
}

int _SsVmSeKeyOn(short vabId, short prog, unsigned short note, unsigned short fine,
                 unsigned short voll, unsigned short volr)
{
    unsigned short vol;
    unsigned short pan;

    if (voll == volr) {
        pan = 64;
        vol = voll;
    } else if (voll > volr) {
        vol = voll;
        pan = (volr * 64) / voll;
    } else {
        vol = volr;
        pan = 127 - (voll * 64) / volr;
    }
    return _SsVmKeyOn(SVM_SEQ_UTILITY, vabId, prog, note, vol, pan);
}

int _SsVmSeKeyOff(short vabId, short prog, unsigned short note)
{
    return _SsVmKeyOff(SVM_SEQ_UTILITY, vabId, prog, note);
}

void KeyOnCheck(void)
{
}
