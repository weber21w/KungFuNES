.DEFAULT_GOAL := all
.SUFFIXES:

BUILD := .build
REGENERATE_ASSETS ?= 0
KERNEL := ../../kernel
CC := avr-gcc
PYTHON ?= python3
PACKROM ?= ../../bin/packrom
MCU := -mmcu=atmega644
empty :=
space := $(empty) $(empty)
MIXER := $(subst $(space),\\$(space),$(abspath audio/apu_inline.s))
FLAGS := $(MCU) -Wall -gdwarf-2 -std=gnu99 -DF_CPU=28636360UL -Os -fsigned-char \
	-ffunction-sections -fno-toplevel-reorder -mcall-prologues -fdata-sections \
	-ffreestanding -fomit-frame-pointer -fmerge-all-constants \
	-DVIDEO_MODE=0 -DVIDEO_MODE_PATH=../demos/KungFu/videoMode4bpp \
	-DKUNGFU_SPLIT_RENDERER=1 -DSOUND_MIXER=3 -DRTLIST_ENABLE=0 -DINTRO_LOGO=0 \
	-DRAM_TILES_COUNT=55 -DTRUE_RANDOM_GEN=0 -DSOUND_CHANNEL_5_ENABLE=0 \
	-DTRANSLUCENT_COLOR=0x28 -DSCREEN_TILES_V=22 -DFIRST_RENDER_LINE=38 \
	-DRESOLUTION_EXT=1 -DVRAM_TILES_H=32 -DSPRITES_AUTO_PROCESS=0 \
	-DNO_EEPROM_FORMAT=1 -DNO_FADER=1 -DMODE3=1 -DCUSTOM_SOUND_MIXER=1 \
	-DNO_CHANNELS=1 -DENABLE_MIXER=0 -DBUFFERED_AUDIO=0 \
	-DAUDIO_OUT_HSYNC_CYCLES=217 -DAUDIO_OUT_VSYNC_CYCLES=261 \
	-DCUSTOM_MIXER_FILE=\"$(MIXER)\"
INCLUDES := -I$(KERNEL) -I$(KERNEL)/petitfatfs
LAYOUT := -Wl,--section-start=.noinit=0x800100,--section-start=.data=0x800200,--section-start=.bss=0x800220,-T,videoMode4bpp/ram-layout.ld
OBJECTS := $(addprefix $(BUILD)/,uzeboxVideoEngineCore.o uzeboxCore.o uzeboxSoundEngineCore.o uzeboxVideoEngine.o voice.o audio.o driver.o bootfs.o bootlib.o spiram.o game.o)
VOICE_BANK := $(addprefix $(BUILD)/voice-bank/,voices.h voices.bin manifest.json)
TITLE_STAGE_ASM := $(BUILD)/4bpp-game/title-stage-avr.inc
PACKED := $(addprefix $(BUILD)/4bpp-game/,palette.inc cold-patterns.bin sparse-patterns.bin) $(TITLE_STAGE_ASM)
GRAPHICS := $(addprefix data/,title.inc stage-hud.inc player.inc clear.inc grippers.inc player-background.inc)
ASSET_TOOLS := $(wildcard tools/build_*.py) tools/packed_palette.py tools/nes_sprite_reference.py tools/nes_player_reference.py tools/nes_staff_reference.py tools/nes_stage_reference.py tools/extract_nes.py tools/score_reference.py

.PHONY: all artwork regenerate clean clean-build
all: default/KungFu.uze

$(BUILD):
	mkdir -p $@

# Normal builds use checked-in data and require no original NES ROM.
# Regeneration is explicit so tool edits never silently require that ROM.
ifeq ($(REGENERATE_ASSETS),1)
artwork: data/title-map.inc data/stage-hud.inc data/player-background.inc $(PACKED)

data/player.inc data/grippers.inc data/clear.inc &: tools/build_player.py \
	tools/nes_sprite_reference.py tools/extract_nes.py data/resources/Kung\ Fu\ (Japan,\ USA).nes
	$(PYTHON) tools/build_player.py

data/title.inc data/tiles.inc &: tools/build_artwork.py tools/extract_nes.py \
	tools/nes_staff_reference.py tools/nes_stage_reference.py tools/nes_player_reference.py \
	data/resources/Kung\ Fu\ (Japan,\ USA).nes
	$(PYTHON) tools/build_artwork.py

data/title-map.inc: data/title.inc tools/build_title_map.py
	$(PYTHON) tools/build_title_map.py

data/stage-hud.inc: data/tiles.inc tools/build_stage_hud.py tools/build_player_background.py \
	tools/nes_sprite_reference.py tools/extract_nes.py data/resources/Kung\ Fu\ (Japan,\ USA).nes
	$(PYTHON) tools/build_stage_hud.py

data/player-background.inc: data/tiles.inc tools/build_player_background.py \
	tools/nes_sprite_reference.py tools/extract_nes.py data/resources/Kung\ Fu\ (Japan,\ USA).nes
	$(PYTHON) tools/build_player_background.py

else
artwork:
	$(MAKE) REGENERATE_ASSETS=1 artwork
endif

regenerate:
	$(MAKE) REGENERATE_ASSETS=1 -B all

$(BUILD)/%.o: kernel/%.s Makefile | $(BUILD)
	$(CC) $(MCU) -Wa,--gdwarf2 -c $< -o $@

$(BUILD)/%.o: audio/%.s Makefile | $(BUILD)
	$(CC) $(MCU) -Wa,--gdwarf2 -c $< -o $@

$(BUILD)/%.o: $(KERNEL)/%.s Makefile | $(BUILD)
	$(CC) $(INCLUDES) $(FLAGS) -MMD -MP -x assembler-with-cpp -c $< -o $@

$(BUILD)/bootlib.o: audio/bootlib.s Makefile | $(BUILD)
	$(CC) $(INCLUDES) $(FLAGS) -MMD -MP -x assembler-with-cpp -c $< -o $@

$(BUILD)/uzeboxVideoEngineCore.o: audio/apu_inline.s videoMode4bpp/core.s videoMode4bpp/videoMode3core.s
$(BUILD)/voice.o: $(BUILD)/voice-bank/voices.h
$(BUILD)/audio.o $(BUILD)/driver.o: $(BUILD)/audio-driver.inc

ifeq ($(REGENERATE_ASSETS),1)
$(BUILD)/attract-inputs.inc: tools/build_attract_inputs.py tools/nes_player_reference.py data/resources/Kung\ Fu\ (Japan,\ USA).nes | $(BUILD)
	$(PYTHON) tools/build_attract_inputs.py

endif

# Retain line relocations for the qualified AVR linker's relaxation pass.
$(BUILD)/game.o: gameplay/KungFu.s $(BUILD)/attract-inputs.inc $(TITLE_STAGE_ASM) $(wildcard gameplay/*.inc) Makefile | $(BUILD)
	$(CC) $(MCU) -Wa,--gdwarf2,-I,gameplay -c $< -o $@

ifeq ($(REGENERATE_ASSETS),1)
$(PACKED) &: $(GRAPHICS) $(ASSET_TOOLS) \
	data/resources/Kung\ Fu\ (Japan,\ USA).nes | $(BUILD)
	$(PYTHON) tools/build_4bpp_game.py

$(VOICE_BANK) &: $(PACKED) $(GRAPHICS) data/title-map.inc $(ASSET_TOOLS) \
	tools/nes_scene_reference.py tools/capture_scenes.lua tools/fceux_realpath_compat.c \
	data/resources/Kung\ Fu\ (Japan,\ USA).nes
	$(PYTHON) tools/build_voice_bank.py

$(BUILD)/audio-driver.inc: tools/build_audio_driver.py $(BUILD)/voice-bank/manifest.json
	$(PYTHON) tools/build_audio_driver.py

else
$(PACKED) $(VOICE_BANK) $(BUILD)/attract-inputs.inc $(BUILD)/audio-driver.inc: $(BUILD)/%: data/prebuilt/%
	mkdir -p $(@D)
	cp $< $@
endif

$(BUILD)/KungFu.elf: $(OBJECTS) videoMode4bpp/ram-layout.ld
	$(CC) $(MCU) $(LAYOUT) -Wl,--gc-sections,--relax,-Map=$(BUILD)/KungFu.map $(OBJECTS) -o $@

$(BUILD)/KungFu.hex: $(BUILD)/KungFu.elf
	avr-objcopy -O ihex -R .eeprom $< $@

default/KungFu.uze: $(BUILD)/KungFu.hex $(VOICE_BANK) $(PACKED) gameinfo.properties gameplay/asset-contract.json \
	tools/check_gameplay_assembly.py tools/check_flash_budget.py tools/check_packaged_assets.py tools/check_palette_pages.py
	$(PYTHON) tools/check_gameplay_assembly.py
	$(PYTHON) tools/check_flash_budget.py $(BUILD)/KungFu.elf
	$(PYTHON) tools/check_palette_pages.py --elf $(BUILD)/KungFu.elf
	mkdir -p $(@D)
	$(PACKROM) $< $@ gameinfo.properties
	$(PYTHON) tools/check_packaged_assets.py

clean-build:
	rm -rf $(BUILD)

clean: clean-build
	rm -f default/KungFu.uze

-include $(OBJECTS:.o=.d)
