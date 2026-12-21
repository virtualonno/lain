#ifndef SCREENS_H
#define SCREENS_H

#include <sys/types.h>

/* About / credits screen and BIN.BIN TIM part loaders. */
void RunAboutScreen(void);
void LoadTimPartAt(int part, int x, int y, int clutX, int clutY);
void LoadTimPart(int part);
u_long *LoadTimPartClut(int part, int clutX, int clutY);

/* Continue prompt, disc-change prompt, and software-upgrade screen. */
int RunContinuePrompt(void);
void EnsureSiteDisc(int siteChange);
int RunUpgradeScreen(void);

/* Voice-test / SPU voice screen. */
void RunVoiceScreen(void);
int StepVoiceScreen(void);
void KeyOnVoice(int voice);
void KeyOffVoice(int voice);

/* End-roll spheres and gate transition scene. */
extern u_char gSphereCollapseDone;

void InitEndRollSpheres(void);
void StepAndSortEndRollSpheres(int stepDelay);
void StepEndRollSpheresCollapse(void);
void InitGateScene(void);
void UpdateGateScene(void);
void RotateTimColumnsRight(void);

/* Loading screens and MDEC quantization settings (src/loading.c). */
extern short gChromaQuant;
extern short gLumaQuant;

int RunP2Screen(void);
int StepTimLoadSequence(int discardPart14);
void LoadLoadingImage(void);
void LoadAltLoadingImage(void);
int DrawLoadingFrame(int resetFrame);

#endif
