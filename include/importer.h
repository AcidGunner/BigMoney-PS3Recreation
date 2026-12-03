#ifndef IMPORTER_H
#define IMPORTER_H

#include <pngdec/pngdec.h>
#include <sysutil/msg.h>

#define GAME_DIR "/dev_hdd0/game/BIGMONEY0/USRDIR/"

extern char global_name[];
extern char global_version[];

extern bool show_logo;
extern bool playing_bgm;

extern float RENDER_SIZE;
extern int RENDERING_PIXELS;
extern float RENDERING_SIZE;

extern int screen_w;
extern int screen_h;

extern int offset_x;
extern int offset_y;
extern int ui_offset_y;

extern int game_loaded;
extern int current_bgm;
extern int start_music;
extern int game_init;

extern int soundtesttrack;

typedef struct
{
    short *pcm;
    int pcm_size;
    int freq;
    int stereo;
    int voice;
} SoundEffect;

SoundEffect sfx_tone1;
SoundEffect sfx_tone2;
SoundEffect sfx_tone3;
SoundEffect sfx_tone4;
SoundEffect sfx_tone5;
SoundEffect sfx_tone6;
SoundEffect sfx_tone7;
SoundEffect sfx_tone8;
SoundEffect sfx_tone9;
SoundEffect sfx_action;

#define TOTAL_SHEETS 2
pngData spritesheet[TOTAL_SHEETS];
u32 sprite_off[TOTAL_SHEETS];

int LoadSFX();
bool init_sfx();

int RandRange(int min, int max);
int max(int min, int max);

void PlaySFX(SoundEffect *sfx);
void StopSFX(SoundEffect *sfx);

void Load_PNG();

void UpdateFPS();
extern int fps;

void DemoCompleteCallback(msgButton button, void *usrData);
void EmptyDialogCallback(msgButton button, void *usrData);
void Initialize();

float lerp(int x, int y, float amount);
float flerp(float x, float y, float amount);

void DebugLog(const char *format, ...);

#endif