// GPL-3.0-only
#ifndef PIT_AUDIO_H
#define PIT_AUDIO_H
#include <stdint.h>
struct mobj_s;
enum Cue { BP_AUTO, BP_SHOT, BP_HURT, BP_TELE, BP_DEATH, BP_SPAWN };
void sound_begin(int split_screen);
void sound_event(enum Cue cue, const struct mobj_s *source);
void sound_mix(int16_t *out, int frames);
unsigned audio_lock(void);
void audio_unlock(unsigned state);
void quiet(void);
enum Song { SONG_MENU, SONG_MATCH };
void music_play(enum Song song);
void music_pause(int paused);
void music_mix(int *out,int frames);
#endif
