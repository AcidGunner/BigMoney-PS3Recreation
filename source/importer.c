#include "importer.h"
#include "assets.h"
#include "libraries.h"
#include "tracker.h"
#include "soundlib/spu_soundlib.h"
#include "soundlib/audioplayer.h"
#include "spu_soundmodule.bin.h"

char global_name[] = "Big Money";
char global_version[] = "v0.1";

bool doLogs = false;

float RENDER_SIZE;
int RENDERING_PIXELS = 16;
float RENDERING_SIZE = 2.0f;

int screen_w = 848 / 2;
int screen_h = 512 / 2;

int offset_x;
int offset_y;
int ui_offset_y = 66;

bool playing_bgm = false;
bool show_warning = false;
bool show_logo = false;

int game_loaded = 0;
int start_music = 0;
int game_init = 0;
int current_bgm = 0;

int fps = 0;
static int frames = 0;
static u64 last_time = 0;

int soundtesttrack = 0;

float lerp(int x, int y, float amount)
{
	return x + amount * (y - x);
}

float flerp(float x, float y, float amount)
{
	return x + amount * (y - x);
}

void UpdateFPS()
{
    u64 now = sysGetSystemTime();
    frames++;

    if(now - last_time >= 1000000ULL)
    {
        fps = frames;
        frames = 0;
        last_time = now;
    }
}

int LoadSFX(SoundEffect *sfx, const void *data, int size)
{
    sfx->pcm_size = size * 20;
	sfx->pcm = memalign(32, sfx->pcm_size);

    if(!sfx->pcm) return 0;
    if(DecodeAudio((void *)data,size,sfx->pcm,&sfx->pcm_size,&sfx->freq,&sfx->stereo) != 0)
    {
        free(sfx->pcm);
        sfx->pcm = NULL;
        return 0;
    }

    return 1;
}

static void *LoadFile(const char *path, u32 *out_size)
{
    FILE *file;
    long file_size;
    void *buffer;

    if (!path || !out_size) return NULL;

    file = fopen(path, "rb");
    if (!file)
    {
        DebugLog("LOAD: Cannot open file: %s\n", path);
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return NULL;
    }

    file_size = ftell(file);

    if (file_size <= 0 || file_size > 0xFFFFFFFF)
    {
        fclose(file);
        return NULL;
    }

    rewind(file);

    buffer = malloc((size_t)file_size);
    if (!buffer)
    {
        fclose(file);
        return NULL;
    }

    if (fread(buffer, 1, (size_t)file_size, file) != (size_t)file_size)
    {
        free(buffer);
        fclose(file);
        return NULL;
    }

    fclose(file);

    *out_size = (u32)file_size;
    return buffer;
}

int LoadSFXFromFile(SoundEffect *sfx, const char *path)
{
    u32 file_size = 0;
    void *data = LoadFile(path, &file_size);
	
    if (!data || file_size <= 0)
    {
        if (data) free(data);
        return 0;
    }
	
    int result = LoadSFX(sfx, data, file_size);
    free(data);
    return result;
}

bool init_sfx()
{
	if(LoadSFXFromFile(&sfx_tone1, GAME_DIR "sounds/tone1.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone2, GAME_DIR "sounds/tone2.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone3, GAME_DIR "sounds/tone3.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone4, GAME_DIR "sounds/tone4.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone5, GAME_DIR "sounds/tone5.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone6, GAME_DIR "sounds/tone6.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone7, GAME_DIR "sounds/tone7.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone8, GAME_DIR "sounds/tone8.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_tone9, GAME_DIR "sounds/tone9.ogg") == 0) return false;
	if(LoadSFXFromFile(&sfx_action, GAME_DIR "sounds/action.ogg") == 0) return false;
	
	return true;
}

int RandRange(int min, int max)
{
	int rndom;
	rndom = rand() % (max-min+1) + min;
	return rndom;
}

int max(int min, int max)
{
	int biggest;
	biggest = (min > max) ? min : max;
	
	return biggest;
}

void PlaySFX(SoundEffect *sfx)
{
	int voice = SND_GetFirstUnusedVoice();
    if (voice < 1) return;
	
    SND_SetVoice(voice, sfx->stereo ? VOICE_STEREO_16BIT : VOICE_MONO_16BIT,
        sfx->freq, 0, sfx->pcm, sfx->pcm_size, 255, 255, NULL);
	
	sfx->voice = voice;
}

void StopSFX(SoundEffect *sfx)
{
    if(sfx->voice >= 1)
    {
        SND_StopVoice(sfx->voice);
        sfx->voice = -1;
    }
}

void Load_PNG()
{
	pngLoadFromBuffer(buttons_bin, buttons_bin_size, &spritesheet[0]);
	pngLoadFromBuffer(logo_bin, logo_bin_size, &spritesheet[1]);
}

void DemoCompleteCallback(msgButton button, void *usrData)
{
    sysProcessExit(0);
}

void EmptyDialogCallback(msgButton button, void *usrData)
{
    // ehhehe fuck this shit
}

void Initialize()
{
	DebugLog("Game initialization...\n");
	u32 spu;
	sysSpuImage spu_image;
	sysSpuInitialize(1, 5);
	sysSpuRawCreate(&spu, NULL);
	sysSpuImageImport(&spu_image, spu_soundmodule_bin, 0);
	sysSpuRawImageLoad(spu, &spu_image);
	
	// int snd_result = SND_Init(spu);
	// DebugLog("SND_Init returned: %d\n", snd_result);
	
	// currently soundlib conflicts with mikmod. todo: fix it
	Tracker_Init();
}

void DebugLog(const char *format, ...)
{
	char buffer[1024];

    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
	
	printf(buffer);
	
	if(doLogs)
	{
		FILE *fp = fopen("/dev_hdd0/game/BIGMONEY0/USRDIR/biglog.txt", "ab");
		if(fp)
		{
			fprintf(fp, buffer);
			fclose(fp);
		}
	}
}