/* Internal interface between LIBMCRD's state machine, BIOS events, and callback stack. */
#ifndef MCRD_INT_H
#define MCRD_INT_H

void UserFuncInit(void);
void UserFuncOpen(long (*func)(long *step));
void UserFuncExecute(void);
long UserFuncComplete(void);

void _card_open(long val);
void _card_close(void);
void _card_start(void);
void _card_stop(void);
void _clr_card_event(void);
int _get_card_event(void);
int _get_card_event_x(void);
int _chk_card_event(void);
int _chk_card_event_x(void);

#endif /* MCRD_INT_H */
