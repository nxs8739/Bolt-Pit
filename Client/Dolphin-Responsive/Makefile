SRC_DOOM = dummy.o am_map.o doomdef.o doomstat.o dstrings.o d_event.o d_items.o d_iwad.o d_loop.o d_main.o d_mode.o d_net.o f_finale.o f_wipe.o g_game.o hu_lib.o hu_stuff.o info.o i_cdmus.o i_endoom.o i_joystick.o i_scale.o i_sound.o i_system.o i_timer.o memio.o m_argv.o m_bbox.o m_cheat.o m_config.o m_controls.o m_fixed.o m_menu.o m_misc.o m_random.o p_ceilng.o p_doors.o p_enemy.o p_floor.o p_inter.o p_lights.o p_map.o p_maputl.o p_mobj.o p_plats.o p_pspr.o p_saveg.o p_setup.o p_sight.o p_spec.o p_switch.o p_telept.o p_tick.o p_user.o r_bsp.o r_data.o r_draw.o r_main.o r_plane.o r_segs.o r_sky.o r_things.o sha1.o sounds.o statdump.o st_lib.o st_stuff.o s_sound.o tables.o v_video.o wi_stuff.o w_checksum.o w_file.o w_main.o w_wad.o z_zone.o w_file_stdc.o i_input.o i_video.o doomgeneric.o asset.o arena.o platform.o pit_audio.o pit_music.o options.o
T?=gc
F=-O2 -fwrapv -fno-strict-aliasing -ffunction-sections -fdata-sections -DDOOMGENERIC_RESX=320 -DDOOMGENERIC_RESY=200 -DNORMALUNIX -DLINUX -DSNDSERV -D_DEFAULT_SOURCE
ifeq ($(T),gc)
CC=$(DEVKITPPC)/bin/powerpc-eabi-gcc
F+=-std=gnu17 -mcpu=750 -meabi -mhard-float -DGEKKO -DHW_DOL -I$(LIBOGC)/gc -I$(LIBOGC)/include
L=-mogc -T gc/options.ld -L$(LIBOGC)/lib/cube -Wl,--start-group -Wl,--wrap=EXI_GetIDEx -lbba -logc -lm -lc -Wl,--end-group
else
ifeq ($(T),linux)
L=-lm -l:libSDL2-2.0.so.0
else
F+=-DHEADLESS
L=-static -lm
endif
endif
all: $(T)/game
soundbank.inc: soundbank.py $(wildcard sounds/*.wav)
	python3 soundbank.py
$(T)/pit_audio.o: soundbank.inc
$(T)/platform.o $(T)/arena.o $(T)/pit_audio.o: pit.h
$(T)/pit_audio.o $(T)/arena.o $(T)/platform.o $(T)/pit_music.o $(T)/p_pspr.o $(T)/p_inter.o $(T)/p_mobj.o $(T)/p_telept.o: pit_audio.h
$(T)/game: $(addprefix $(T)/,$(SRC_DOOM))
	$(CC) $(F) $^ $(L) -Wl,--gc-sections -o $@
$(T)/%.o: %.c
	@mkdir -p $(T)
	$(CC) $(F) -c $< -o $@
$(T)/asset.o: asset.S game.wad music/Metadata.ima music/Paranoia.ima
	@mkdir -p $(T)
	$(CC) $(F) -c $< -o $@

diag: gc/game
	$(CC) $(F) -DPIT_DIAG -c arena.c -o gc/diag.o
	$(CC) $(F) $(filter-out gc/arena.o,$(addprefix gc/,$(SRC_DOOM))) gc/diag.o $(L) -Wl,--gc-sections -o gc/debug
	python3 dol.py gc/debug BoltPit-Debug.dol

ifeq ($(T),head)
.PHONY: audio-test
audio-test: head/game
	$(CC) $(F) audio_test.c $(filter-out head/arena.o head/pit_audio.o,$(addprefix head/,$(SRC_DOOM))) $(L) -Wl,--gc-sections -o head/audio-test
	head/audio-test
endif

ifeq ($(T),head)
.PHONY: referee
referee: head/game
	cp head/game bolt-referee
	chmod +x bolt-referee
endif
$(T)/arena.o: room.inc
ifeq ($(T),head)
.PHONY: score-test
score-test: referee
	$(CC) $(F) score_test.c $(filter-out head/arena.o,$(addprefix head/,$(SRC_DOOM))) $(L) -Wl,--gc-sections -o head/score-test
	head/score-test
	python3 frag_test.py
endif

ifeq ($(T),gc)
gc/options.ld: menu_layout.py $(DEVKITPPC)/powerpc-eabi/lib/ogc.ld $(wildcard $(DEVKITPPC)/powerpc-eabi/lib/libogc_common.ld)
	@mkdir -p gc
	python3 menu_layout.py $(DEVKITPPC)/powerpc-eabi/lib/ogc.ld $@
gc/options.o: options.c pit.h gc/options.ld
	$(CC) $(F) -Os -fno-function-sections -fno-data-sections -fno-merge-constants -fno-asynchronous-unwind-tables -fno-unwind-tables -msdata=none -c $< -o gc/menu.tmp
	$(DEVKITPPC)/bin/powerpc-eabi-objcopy --rename-section .text=.menu_code --rename-section .rodata=.menu_const --rename-section .bss=.menu_state,alloc,load,contents,data gc/menu.tmp $@
endif
$(T)/platform.o: dolphin.inc
